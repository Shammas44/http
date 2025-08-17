#ifndef URL_HTTP_H
#define URL_HTTP_H
#define T HTTP_Url

typedef struct T {
  char * full;
  char * host;
  char * port;
  char * path;
  char * protocol;
} T;

T *HTTP_url_constructor(char*url);

int HTTP_url_destructor(T*url);

void HTTP_url_print(T*url);

#undef T
#endif 
