#include <http.h>
#include <criterion/criterion.h>
#define T HTTP_Message

T*message = NULL;
static void setup(void) {
  JSON_Item item = {.value = "Hello World", .type = JSON_t_string};
  HTTP_Msg_args args = (HTTP_Msg_args){.item=item, .code=HTTP_Message_t_stop};
  message = HTTP_message_constructor(args);
}

static void teardown(void) {}

Test(message_constructor, build, .init = setup, .fini = teardown) {
  cr_expect_not_null(message);
}

Test(message_code, retrieve_value, .init = setup, .fini = teardown) {
  cr_expect_not_null(message);
  HTTP_Message_t type = message->get_code(message);
  cr_expect_eq(type, HTTP_Message_t_stop);
}

Test(message_value, retrieve_value, .init = setup, .fini = teardown) {
  cr_expect_not_null(message);
  JSON_Item item = message->get_value(message);
  cr_expect_eq(item.type, JSON_t_string);
  cr_expect_eq(strcmp(item.value, "Hello World"), 0);
}

Test(message_code, write, .init = setup, .fini = teardown) {
  cr_expect_not_null(message);
  HTTP_Message_t new = HTTP_Message_t_candle;
  message->set_code(message,new);
  HTTP_Message_t type = message->get_code(message);
  cr_expect_eq(type, HTTP_Message_t_candle);
}

Test(message_value, write, .init= setup, .fini = teardown) {
  cr_expect_not_null(message);
  JSON_Item new = {.value = "Hello", .type = JSON_t_string};
  message->set_value(message,new);
  JSON_Item item = message->get_value(message);
  cr_expect_eq(item.type, JSON_t_string);
  cr_expect_eq(strcmp(item.value, "Hello"), 0);
}

#undef T
