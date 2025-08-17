#ifndef SSLWRAPPER_HTTP_H
#define SSLWRAPPER_HTTP_H
#include <netdb.h>
#include <openssl/rand.h>

#define T HTTP_SslWrapper

extern SSL_CTX*ctx;

typedef struct T T;

struct T {
    void* __destructor;
    void (*destructor)(T*self);
    SSL *(*get)(T*self);
    int (*connect)(T*self);
    int (*write)(T*self,char*payload,int payload_length);
    int (*read)(T*self,char**out,size_t*out_length);
    int (*get_last_error)(T*self);
    int (*cleanup)(T*self);
    SSL* (*new)(T*self);
    int (*set_context)(T*self);
    int (*set_host)(T*self,char*host);
    int (*set_fd)(T*self,int fd);
    int (*shutdown)(T*self);
    void*__private;
};

T* HTTP_sslWrapper_constructor();
#undef T
#endif
