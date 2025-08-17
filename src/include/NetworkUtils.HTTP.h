#ifndef NETWORKUTILS_HTTP_H
#define NETWORKUTILS_HTTP_H
#include "Url.HTTP.h"
#include <netdb.h>

#define T HTTP_NetworkUtils

typedef struct T T;

struct T {
  void (*destructor)(T *self);
  struct addrinfo *(*adresses)(T *self, HTTP_Url *url);
  int (*socket)(T *self, struct addrinfo *addresses);
  void (*free)(T *self, int sockfd, struct addrinfo *addresses);
  void (*close_sockfd)(T *self, int sockfd);
  int (*connect)(T *self, int sockfd, struct addrinfo *address);
  int (*address_to_human_format)(T *self, struct addrinfo *addresse, char *ip, char *protocol);
  void *__private;
};

T *HTTP_networkUtils_constructor();
#undef T
#endif
