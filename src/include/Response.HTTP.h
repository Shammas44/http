#ifndef RESPONSE_HTTP_H
#define RESPONSE_HTTP_H
#include <json.h>

#define T HTTP_Response

typedef struct T T;

struct T {
  void (*destructor)(T *self);
  char *(*stringify)(T *self);
  char *(*body)(T *self);
  char *(*status)(T *self);
  JSON_Map *(*headers)(T *self);
  JSON_Item (*header)(T *self, char *key);
  char *(*content_type)(T *self);
  void *__private;
};

T *HTTP_response_constructor(JSON_Map *map);
#undef T
#endif
