#ifndef CLIENT_HTTPS_H
#define CLIENT_HTTPS_H
#include "SslWrapper.HTTP.h"
#include "Request.HTTP.h"
#include "Response.HTTP.h"
#include "NetworkUtils.HTTP.h"

#define T HTTP_Client

/**
 * @TODO
 */
#define KEY(index) \
({ \
  char* _key = httpsresponsekeys[index]; \
  _key; \
})

/**
 * The recommanded way to create an HTTP_Client
 */
#define HTTP_CLIENT() \
({ \
  HTTP_NetworkUtils *utils = HTTP_networkUtils_constructor(); \
  HTTP_SslWrapper *ssl = HTTP_sslWrapper_constructor(); \
  HTTP_Client *http = HTTP_client_constructor(utils, ssl); \
  http; \
})

/**
 * Create a Stub HTTP_Client (For testing usage only)
 *   @param response_body (char*) a generic response body
 */
#define HTTP_CLIENT_STUB(response_body) \
({ \
  HTTP_NetworkUtils *utils = HTTP_networkUtilsStub_constructor(); \
  HTTP_SslWrapper *ssl = HTTP_sslWrapperStub_constructor(response_body); \
  HTTP_Client *http = HTTP_client_constructor(utils, ssl); \
  http; \
})

typedef struct T T;

/**
 * An heap allocated HTTP_Client
 *   destructor    Free the structure
 *   fetch         Perform an http request, http method is provided in the request itself
 *   get           Perform an http GET request
 *   post          Perform an http POST request
 *   put           Perform an http PUT request
 *   patch         Perform an http PATCH request
 *   delete        Perform an http DELETE request
 *   ws_handshake  @TODO
 *   __private     Private property (for internal use only)
 */
struct T {
  void (*destructor)(T *https);
  HTTP_Response *(*fetch)(T *self, HTTP_Request *request);
  HTTP_Response *(*get)(T *self, HTTP_Request *request);
  HTTP_Response *(*post)(T *self, HTTP_Request *request);
  HTTP_Response *(*put)(T *self, HTTP_Request *request);
  HTTP_Response *(*patch)(T *self, HTTP_Request *request);
  HTTP_Response *(*delete)(T *self, HTTP_Request *request);
  SSL *(*ws_handshake)(T *self, HTTP_Request *request);
  void *__private;
};
 
/**
 * Create an Http client
 *   @param network  @TODO
 *   @param ssl      @TODO
 *   @return         an HTTP_Client instance
 */
T *HTTP_client_constructor(HTTP_NetworkUtils *network, HTTP_SslWrapper *ssl);

#undef T
#endif
