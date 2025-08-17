#ifndef HTTPSREQUEST_H
#define HTTPSREQUEST_H
#include <openssl/ssl.h>
#include "Url.HTTP.h"
#define T HTTP_Request

typedef struct T T;
typedef enum {
  HTTP_t_GET,
  HTTP_t_POST,
  HTTP_t_PUT,
  HTTP_t_PATCH,
  HTTP_t_DELETE,
  HTTP_t_HEAD,
  HTTP_t_OPTIONS,
  HTTP_t_TRACE,
  HTTP_t_CONNECT
} HTTP_t;

typedef struct {
  char *url;
  HTTP_t method;
  char *body;
  char **headers;
  size_t header_count;
} HTTP_Request_prefill;

struct T {
  void (*destructor)(T *request);
  T *(*set_method)(T *request, HTTP_t method);
  T *(*set_body)(T *request, char *body);
  T *(*add_header)(T *request, char *header);
  T *(*set_url)(T *request, char *url);
  int (*stringify)(T *request, char **out);
  void (*print)(T *request);
  SSL *(*get_connection)(T *request);
  HTTP_Url *(*get_url)(T *request);
  void *__private;
};

T *HTTP_request_constructor(HTTP_Request_prefill prefill);

#undef T
#endif
