#ifndef SSLWRAPPER_STUB_HTTP_H
#define SSLWRAPPER_STUB_HTTP_H
#include "SslWrapper.HTTP.h"

#define T HTTP_SslWrapperStub

typedef HTTP_SslWrapper T;

T* HTTP_sslWrapperStub_constructor(char*response_body);
#undef T
#endif
