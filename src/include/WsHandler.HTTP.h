#ifndef WSHANDLER_HTTP_H
#define WSHANDLER_HTTP_H
#include "Client.HTTP.h"
#include <openssl/ssl.h>

#define T HTTP_WsHandler

typedef void (*HTTP_Wshandler_on_frame_receive)(void *caller, void *newState);
typedef struct T T;

struct T {
  void (*destructor)(T *self);
  SSL *(*handshake)(T *self, HTTP_Request *request);
  void (*send)(T *self, SSL *ssl, const char *message);
  int (*listen)(T *self, SSL *ssl, void *caller, HTTP_Wshandler_on_frame_receive update);
  HTTP_Client *(*get_https_handler)(T *self);
  void (*send_close)(T *self, SSL *ssl);
  void *__private;
};

T *wsHandler_constructor(HTTP_Client *https);

#undef T
#endif
