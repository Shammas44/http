#include "Client.HTTP.h"
#include "Parser.HTTP.h"
#include <json.h>
#include <openssl/err.h>
#include <openssl/rand.h>
#include <string.h>

#define SOCKET int
#define CLOSESOCKET(s) close(s)
#define ISVALIDSOCKET(s) ((s) >= 0)
#define GETSOCKETERRNO() (errno)
#define ONERROR(s) ((s) < 0)
#define MAX_TIMEOUT_SECONDS 5 // Change this according to your desired timeout
#define T HTTP_Client

typedef struct {
  HTTP_Parser *response_parser;
  HTTP_NetworkUtils*network;
  HTTP_SslWrapper*ssl;
} Private;

// =========================================================================="
// Prototypes functions
// =========================================================================="

static void __destructor(HTTP_Client *https);
static HTTP_Response* __fetch(T*self,HTTP_Request *request);
static HTTP_Response* __get(T*self,HTTP_Request *request);
static HTTP_Response* __post(T*self,HTTP_Request*request);
static HTTP_Response* __put(T*self,HTTP_Request *request);
static HTTP_Response* __patch(T*self,HTTP_Request *request);
static HTTP_Response* __delete(T*self,HTTP_Request *request);
static SSL* __ws_handshake(T*self,HTTP_Request *request);

static int _$send_request(T*self,HTTP_Request *request, int* sockfd);
static void _$cleanup(T*self, int sockfd);
static HTTP_Response *_$receive(T*self);
static char* _$buffer_init(size_t size);

// =========================================================================="
// Public functions
// =========================================================================="

T * HTTP_client_constructor(HTTP_NetworkUtils*network,HTTP_SslWrapper*ssl){
  if(network == NULL) return NULL;
  if(ssl == NULL) return NULL;
  HTTP_Client * https = (HTTP_Client*)malloc(sizeof(HTTP_Client));
  Private *private = malloc(sizeof(Private));
  HTTP_Parser *parser = HTTP_parser_constructor();
  HTTP_Parser_config config = {.type = HTTP_Parser_response,.jsonBody=false};
  HTTP_Parser_config *c = (HTTP_Parser_config *) &config;
  parser->config(parser,c);
  private->response_parser = parser;
  private->network = network;
  private->ssl = ssl;
  https->__private = private;
  https->destructor = __destructor;
  https->ws_handshake = __ws_handshake;
  https->fetch = __fetch;
  https->get = __get;
  https->post = __post;
  https->put = __put;
  https->patch = __patch;
  https->delete = __delete;
  return https;
}

// =========================================================================="
// Private functions
// =========================================================================="

static void __destructor(T *self){
  Private *private = self->__private;
  HTTP_Parser *parser = private->response_parser;
  parser->destructor(parser);
  HTTP_SslWrapper *sslWrapper = private->ssl;
  sslWrapper->destructor(sslWrapper);
  free(private);
  free(self);
}

static HTTP_Response* __fetch(T*self,HTTP_Request *request){
  int *sockfd = malloc(sizeof(int));

  int status = _$send_request(self,request, sockfd);
  if(status >0) return NULL;
  HTTP_Response * response = _$receive(self);
  if(!response){
    return NULL;
  }
  _$cleanup(self, *sockfd);
  request->destructor(request);
  return response;
}

static SSL* __ws_handshake(T*self,HTTP_Request *request){
  Private *private = self->__private;
  HTTP_SslWrapper *sslWrapper = private->ssl;
  int *sockfd = malloc(sizeof(int));

  request->set_method(request,HTTP_t_GET);
  int status1 = _$send_request(self,request, sockfd);
  if(status1 >0) return NULL;
  HTTP_Response * res = _$receive(self);
  if(!res) return NULL;
  
  char *status = res->status(res);

  if(strcmp("101",status) != 0) _$cleanup(self, *sockfd);
  request->destructor(request);
  return sslWrapper->get(sslWrapper);
}

static HTTP_Response* __get(T*self,HTTP_Request *request){
  request->set_method(request,HTTP_t_GET);
  return __fetch(self,request);
}

static HTTP_Response* __post(T*self,HTTP_Request*request){
  request->set_method(request,HTTP_t_POST);
  return __fetch(self,request);
}

static HTTP_Response* __put(T*self,HTTP_Request *request){
  request->set_method(request,HTTP_t_PUT);
  return __fetch(self,request);
}

static HTTP_Response* __patch(T*self,HTTP_Request *request){
  request->set_method(request,HTTP_t_PATCH);
  return __fetch(self,request);
}

static HTTP_Response* __delete(T*self,HTTP_Request *request){
  request->set_method(request,HTTP_t_DELETE);
  return __fetch(self,request);
}

static int _$send_request(T*self, HTTP_Request *request, int* sockfd){
  Private * private = self->__private;
  HTTP_SslWrapper *sslWrapper = private->ssl;
  SSL*ssl;
  HTTP_NetworkUtils *network = private->network;
  struct addrinfo *add_info = NULL;
  HTTP_Url * url = request->get_url(request);
  int status = 0;
  char *host = url->host;
  int error = 0;

  while (error == 0) {

    add_info = network->adresses(network,url);
    if (ONERROR(add_info)) break;

    *sockfd = network->socket(network,add_info);
    if (!ISVALIDSOCKET(*sockfd)) break;

    status = network->connect(network,*sockfd, add_info);
    if (status) break;

    if (!ctx) break;

    ssl = sslWrapper->new(sslWrapper);
    if (!ssl) break; 

    status = sslWrapper->set_host(sslWrapper, host);
    if (status) break; 

    status = sslWrapper->set_fd(sslWrapper,*sockfd);
    if(status<0) break;

    status = sslWrapper->connect(sslWrapper);
    if(status<0) break;

    char *str_request = NULL;

    int request_len = request->stringify(request, &str_request);
    status = sslWrapper->write(sslWrapper,str_request,request_len);

    free(str_request);
    if (status == -1) break; 
    break;
  }
  if (add_info != NULL) freeaddrinfo(add_info);
  return error;
}

static HTTP_Response *_$receive(T*self) {
  Private *private = self->__private;
  HTTP_SslWrapper *sslWrapper = private->ssl;
  HTTP_Parser *parser = private->response_parser;
  parser->config(parser, &((HTTP_Parser_config){.type = HTTP_Parser_response,.jsonBody=false}));
  size_t response_size = 0;
  size_t response_capacity = 4096;
  char *raw_response = _$buffer_init(response_capacity);
  int status = sslWrapper->read(sslWrapper,&raw_response, &response_size);
  if (status) return NULL;
  JSON_Map* map = parser->parse(parser,raw_response);
  HTTP_Response * response = HTTP_response_constructor(map);
  free(raw_response);
  return response;
}

static void _$cleanup(T*self, int sockfd){
  Private *private = self->__private;
  HTTP_SslWrapper *sslWrapper = private->ssl;
  HTTP_NetworkUtils *network = private->network;
  sslWrapper->shutdown(sslWrapper);
  network->close_sockfd(network,sockfd);
}

static char* _$buffer_init(size_t size) {
    char *response = malloc(size);
    if (!response) {
        return NULL;
    }
    return response;
}
