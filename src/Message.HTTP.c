#include "Message.HTTP.h"
#include <stdlib.h>
#define T HTTP_Message

typedef struct {
  void * destructor;
} IsDestroyable;

typedef struct {
  JSON_Item value;
  HTTP_Message_t code;
} Private;

static IsDestroyable d;

static void __destructor(T *self);
static JSON_Item __get_value(T *self);
static void __set_value(T *self,JSON_Item new);
static HTTP_Message_t __get_code(T *self);
static void __set_code(T *self,HTTP_Message_t new);

T *HTTP_message_constructor(HTTP_Msg_args args) {
  T *self = (T *)malloc(sizeof(T));
  Private *private = (Private *)malloc(sizeof(Private));
  d.destructor = __destructor;
  private->value = args.item;
  private->code = args.code;
  self->__destructor = &d;
  self->__private = private;
  self->destructor = __destructor;
  self->get_value = __get_value;
  self->set_value = __set_value;
  self->get_code = __get_code;
  self->set_code = __set_code;
  return self;
}

static void __destructor(T *self) {
  Private *private = self->__private;
  free(private);
  free(self);
}

static JSON_Item __get_value(T *self){
  Private *private = self->__private;
  return private->value;
}

static void __set_value(T *self,JSON_Item new){
  Private *private = self->__private;
  private->value = new;
}

static HTTP_Message_t __get_code(T *self){
  Private *private = self->__private;
  return private->code;
}

static void __set_code(T *self, HTTP_Message_t new){
  Private *private = self->__private;
  private->code = new;
}

#undef T
