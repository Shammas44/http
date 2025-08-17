#ifndef NETWORKWRAPPERSTUB_HTTP_H
#define NETWORKWRAPPERSTUB_HTTP_H
#include "NetworkUtils.HTTP.h"

#define T HTTP_NetworkUtilsWrapperStub

typedef HTTP_NetworkUtils T;

T* HTTP_networkUtilsWrapperStub_constructor();
#undef T
#endif
