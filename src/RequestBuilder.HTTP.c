#include "RequestBuilder.HTTP.h"

#define T HTTP_RequestBuilder

static T *__build(T *builder, char* url);
static T *__set_body(T *builder, char* body);
static T *__add_header(T *builder, char* header);
static T *__set_method(T *builder, HTTP_t method);
static HTTP_Request *__get(T *builder);
static void __destructor(T *builder);

T *HTTP_requestBuilder_constructor(){
  T *builder = malloc(sizeof(T));
  builder->destructor = __destructor;
  builder->build = __build;
  builder->set_body = __set_body;
  builder->add_header = __add_header;
  builder->set_method = __set_method;
  builder->get = __get;
  builder->__private = NULL;
  return builder;
}

 static T *__build(T *builder, char* url){
  HTTP_Request_prefill prefill = {};

  char *headers[] = {
      "Connection: close",
  };

  prefill.url = url;
  prefill.method = HTTP_t_GET;
  prefill.body = NULL;
  prefill.headers = NULL;
  prefill.header_count = 0;
  prefill.headers = headers;

  HTTP_Request *request = HTTP_request_constructor(prefill);
  builder->__private = request;
  return builder;
}

static void __destructor(T *builder){
  HTTP_Request *request = builder->__private;
  if(request != NULL){
    request->destructor(request);
  }
  free(builder);
}

static T *__set_body(T *builder, char* body){
  HTTP_Request *request = builder->__private;
  request->set_body(request, body);
  return builder;
}

 static T *__add_header(T *builder, char* header){
  HTTP_Request *request = builder->__private;
  request->add_header(request, header);
  return builder;
}

 static T *__set_method(T *builder, HTTP_t method){
  HTTP_Request *request = builder->__private;
  request->set_method(request, method);
  return builder;
}

 static HTTP_Request *__get(T *builder){
  HTTP_Request *request = builder->__private;
  builder->__private = NULL;
  return request;
}
#undef T
