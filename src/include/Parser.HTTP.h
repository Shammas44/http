#ifndef RESPONSEPARSER_HTTP_H
#define RESPONSEPARSER_HTTP_H
#include <stdbool.h>

#define T HTTP_Parser

typedef struct T T;

typedef enum {
  HTTP_Parser_request,
  HTTP_Parser_response,
} HTTP_Parser_type;

typedef struct {
  bool jsonBody;
  HTTP_Parser_type type;
} HTTP_Parser_config;

struct T {
  void (*destructor)(T *parser);
  void *(*parse)(T *parser, char *input);
  void (*config)(T *parser, HTTP_Parser_config *config);
  void *__private;
};

T *HTTP_parser_constructor();

#undef T
#endif
