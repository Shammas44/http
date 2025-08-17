#ifndef MESSAGE_HTTP_H
#define MESSAGE_HTTP_H
#include <json.h>
#define T HTTP_Message
typedef struct T T;

typedef enum {
  HTTP_Message_t_empty,
  HTTP_Message_t_candle,
  HTTP_Message_t_stop,
  HTTP_Message_t_unknown
} HTTP_Message_t;

typedef struct {
  JSON_Item item;
  HTTP_Message_t code;
} HTTP_Msg_args;

struct T {
  void *__destructor;
  void (*destructor)(T *self);
  JSON_Item (*get_value)(T *self);
  void (*set_value)(T *self, JSON_Item new);
  HTTP_Message_t (*get_code)(T *self);
  void (*set_code)(T *self, HTTP_Message_t code);
  void *__private;
};

T *HTTP_message_constructor(HTTP_Msg_args args);
#undef T
#endif
