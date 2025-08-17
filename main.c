#include <http.h>
#include <stdio.h>

int main() {
  HTTP_Client *http = HTTP_CLIENT();
  HTTP_RequestBuilder *builder = HTTP_requestBuilder_constructor();
  builder->build(builder, "https://swapi.dev/api/people/1");
  HTTP_Request *request = builder->get(builder);
  // char *out;
  // request->stringify(request, &out);
  // puts(out);
  HTTP_Response *response = http->get(http, request);
  char *string = response->stringify(response);
  (void)(string);
  puts(string);
}
