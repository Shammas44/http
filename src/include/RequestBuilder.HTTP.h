#ifndef HTTPSREQUESTBUILDER_HTTP_H
#define HTTPSREQUESTBUILDER_HTTP_H
#include "Request.HTTP.h"

#define T HTTP_RequestBuilder

typedef struct T T;

struct T {
  T *(*build)(T *builder, char *url);
  T *(*set_body)(T *builder, char *body);
  T *(*add_header)(T *builder, char *header);
  T *(*set_method)(T *builder, HTTP_t method);
  HTTP_Request *(*get)(T *builder);
  void (*destructor)(T *builder);
  void *__private;
};

T *HTTP_requestBuilder_constructor();
#undef T
#endif
