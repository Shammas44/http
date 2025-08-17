#include "Request.HTTP.h"
#include <string.h>

#define T HTTP_Request
#define ISVALIDSOCKET(s) ((s) >= 0)
#define ONERROR(s) ((s) < 0)
#define CLOSESOCKET(s) close(s)
#define GET_MESSAGE_FROM_REQUEST(req) \
({ \
  Message *_message = (Message *)req->__private; \
  _message; \
})

// =========================================================================="
// Data structures
// =========================================================================="

typedef struct {
    HTTP_Url* url;
    char method[8]; 
    char* body;
    size_t body_length;
    char** headers;
    size_t header_count;
} Message;

// =========================================================================="
// Prototypes functions
// =========================================================================="

static void __destructor(T * request);
static int __stringify(T * request, char **out);
static void __print(T *request);
static char *__method_to_string(HTTP_t method);
static T *__set_method(T *req, HTTP_t method);
static T *__set_body(T *req, char* body);
static T *__add_header(T *req, char* header);
static HTTP_Url *__get_url(T* request);

T *HTTP_request_constructor(HTTP_Request_prefill prefill) {
  Message *message = malloc(sizeof(Message));
  T *request = malloc(sizeof(T));
  request->print = __print;
  request->stringify = __stringify;
  request->destructor = __destructor;
  request->set_body = __set_body;
  request->set_method = __set_method;
  request->add_header = __add_header;
  request->get_url = __get_url;
  request->__private = message;

  //message->url
  HTTP_Url *url = HTTP_url_constructor(prefill.url);
  message->url = url;
  sprintf(message->method, "%s", __method_to_string(prefill.method));
  //message->body
  char *body;
  size_t body_length = prefill.body!=NULL ? strlen(prefill.body) : 0;
  if(body_length > 0){
    body = malloc(sizeof(char)* body_length);
    sprintf(body, "%s", prefill.body);
    message->body = body;
    message->body_length = body_length;
  }else {
    message->body = NULL;
    message->body_length = 0;
  }
  //message->headers
  char **headers = malloc(sizeof(char*) * 10);
  if (headers != NULL) {
    for (size_t i = 0; i < 10; i++) {
      headers[i] = malloc(sizeof(char) * 200);
      if (headers[i] != NULL) {
        if (i < prefill.header_count && prefill.headers[i] != NULL) {
          strncpy(headers[i], prefill.headers[i], 127); // Copy up to 127 characters
          headers[i][127] = '\0'; // Ensure null-termination
        } else {
          headers[i][0] = '\0'; // Empty string or null if not required
        }
      }
    }
  }
  message->headers = headers;
  message->header_count = prefill.header_count;
  return request;
}

static void __destructor(T *request) {
  Message * message = GET_MESSAGE_FROM_REQUEST(request);
  // if(message->ssl!=NULL) SSL_free(message->ssl);
  HTTP_url_destructor(message->url);
  for (int i = 0; i < 10; i++) {
    free(message->headers[i]);
  }
  free(message->headers);
  if(message->body_length >0)free(message->body);
  free(message);
  free(request);
}

static void __print(T *request){
  Message *message = GET_MESSAGE_FROM_REQUEST(request);
  puts("");
  printf("Method: %s\n", message->method);
  printf("Body: %s\n", message->body);
  printf("Body length: %zu\n", message->body_length);
  printf("Header count: %zu\n", message->header_count);
  printf("Headers: \n");
  for (size_t i = 0; i < message->header_count; i++) {
    printf("\t%s\n", message->headers[i]);
  }
  HTTP_url_print(message->url);
}

static int __stringify(T *request, char **out) {
  Message *message = GET_MESSAGE_FROM_REQUEST(request);
  char * host = message->url->host;
  char * path = message->url->path;
  // Estimate the length of the request string
  size_t length = strlen(message->method) + strlen(path) + strlen(host) + 100; // Adding 100 for additional characters

  for (size_t i = 0; i < message->header_count; i++) {
    length += strlen(message->headers[i]) +
              2; // Additional characters for newline and carriage return
  }

  if (message->body) {
    length += message->body_length +
              2; // Additional characters for newline and carriage return
  }

  *out = (char *)malloc(length);

  if (!out) {
    return -1;
  }
  // Construct the request line
  int offset = sprintf(*out, "%s %s HTTP/1.1\r\nHost: %s\r\n", message->method,
                       path, host);
  // Append the headers
  for (size_t i = 0; i < message->header_count; i++) {
    offset += sprintf((*out) + offset, "%s\r\n", message->headers[i]);
  }
  // append Content-Length header
  offset +=
      sprintf((*out) + offset, "Content-Length: %zu\r\n", message->body_length);
  // Append an extra newline before the body, if any
  offset += sprintf((*out) + offset, "\r\n");
  // Append the body, if any
  if (message->body) {
    memcpy(*out + offset, message->body, message->body_length);
    offset += message->body_length;
  }
  // Null-terminate the request string
  (*out)[offset] = '\0';
  return offset;
}

static char* __method_to_string(HTTP_t method) {
    char* methods[] = {
        [HTTP_t_GET] = "GET",
        [HTTP_t_POST] = "POST",
        [HTTP_t_PUT] = "PUT",
        [HTTP_t_DELETE] = "DELETE",
        [HTTP_t_PATCH] = "PATCH",
        [HTTP_t_HEAD] = "HEAD",
        [HTTP_t_OPTIONS] = "OPTIONS",
        [HTTP_t_CONNECT] = "CONNECT",
        [HTTP_t_TRACE] = "TRACE"
    };

    if (method >= HTTP_t_GET && method <= HTTP_t_TRACE) {
        return methods[method];
    } else {
        return NULL; // Invalid method
    }
}

static T *__set_method(T *request, HTTP_t method){
  Message *message = GET_MESSAGE_FROM_REQUEST(request);
  sprintf(message->method, "%s", __method_to_string(method));
  return request;
}

static T *__set_body(T *request, char* body){
  Message *message = GET_MESSAGE_FROM_REQUEST(request);
  message->body = body;
  message->body_length = strlen(body);
  return request;
}

static T *__add_header(T *request, char* header){
  Message *message = GET_MESSAGE_FROM_REQUEST(request);
  int header_count = message->header_count;
  if(header_count < 10){
    message->header_count ++;
    sprintf(message->headers[header_count],"%s",header); 
  }
  return request;
}

static HTTP_Url *__get_url(T* request){
  Message *message = GET_MESSAGE_FROM_REQUEST(request);
  return message->url;
}
