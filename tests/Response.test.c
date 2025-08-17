#include <http.h>
#include <logger.h>
#include <criterion/criterion.h>
#define T HTTP_Response

static char *res200 = "HTTP/1.1 200 OK\r\n"
                           "Content-Length: 13\r\n"
                           "Content-Type: text/plain\r\n"
                           "\r\n\r\n"
                           "Hello, World!";


static char *noType = "HTTP/1.1 200 OK\r\n"
                           "Content-Length: 13\r\n"
                           "\r\n\r\n"
                           "Hello, World!";

static char *noLength = "HTTP/1.1 200 OK\r\n"
                           "Content-Type: text/plain\r\n"
                           "\r\n\r\n"
                           "Hello, World!";

JSON_Map *response_map = NULL;

static HTTP_Parser *parser = NULL;

static void setup(void) {
  LOG_runtimeLogger_reset();
  runtimeLogger_mode = LOG_RuntimeLogger_mode_silent;
  parser = HTTP_parser_constructor();
  HTTP_Parser_config config = {.type = HTTP_Parser_response,.jsonBody=false};
  parser->config(parser, &config);
  response_map = parser->parse(parser,res200);
}

static void teardown(void) {}

Test(httpsResponse, build, .init = setup, .fini = teardown) {
  T *response = HTTP_response_constructor(response_map);
  cr_assert_not_null(response, "Result should not be NULL");
}

Test(httpsResponse, build_param_check, .init=setup, .fini = teardown) {
  JSON_Map* map1 = parser->parse(parser,noType);
  T *res1 = HTTP_response_constructor(map1);
  cr_assert_null(res1, "Result should be NULL");
  JSON_Map* map2 = parser->parse(parser,noLength);
  T *res2 = HTTP_response_constructor(map2);
  cr_assert_null(res2, "Result should be NULL");
}

Test(httpsResponse, status, .init = setup, .fini = teardown) {
  T *response = HTTP_response_constructor(response_map);
  char *status = response->status(response);
  cr_assert_eq(strcmp(status, "200"), 0, "Status should be '200'");
}

Test(httpsResponse, headers, .init = setup, .fini = teardown) {
  T *response = HTTP_response_constructor(response_map);
  JSON_Map *headers = response->headers(response);
  cr_assert_not_null(headers, "Headers should not be NULL");
  char *type = headers->get(headers,KEY(HTTP_RK_Content_Type)).value;
  char *length = headers->get(headers,KEY(HTTP_RK_Content_Length)).value;
  cr_assert_eq(strcmp(type, "text/plain"), 0, "Incorrect Content-Type");
  cr_assert_eq(strcmp(length, "13"), 0, "Incorrect Content-Length");
}

Test(httpsResponse, header, .init = setup, .fini = teardown) {
  T *response = HTTP_response_constructor(response_map);
  char*type = response->header(response,KEY(HTTP_RK_Content_Type)).value;
  char *length = response->header(response,KEY(HTTP_RK_Content_Length)).value;
  cr_assert_eq(strcmp(type, "text/plain"), 0, "Incorrect Content-Type");
  cr_assert_eq(strcmp(length, "13"), 0, "Incorrect Content-Length");
}

Test(httpsResponse, get_body, .init = setup, .fini = teardown) {
  T *response = HTTP_response_constructor(response_map);
  char *body = response->body(response);
  cr_assert_eq(strcmp(body, "Hello, World!"), 0, "Body is not correct");
}

Test(httpsResponse, content_type, .init = setup, .fini = teardown) {
  T *response = HTTP_response_constructor(response_map);
  char *body = response->content_type(response);
  cr_assert_eq(strcmp(body, "text/plain"), 0, "Incorrect Content-Type");
}

Test(httpsResponse, strinfigy, .init = setup, .fini = teardown) {
  T *response = HTTP_response_constructor(response_map);
  char*out = response->stringify(response);
  cr_assert_eq(strcmp(out, res200), 0, "Stringify should return the same string");
}

#undef T
