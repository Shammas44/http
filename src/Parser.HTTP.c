#include "Parser.HTTP.h"
#include "Response.keys.HTTP.h"
#include <logger.h>
#include <json.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define T HTTP_Parser

typedef struct {
  bool jsonBody;
  HTTP_Parser_type type;
} Private;

typedef struct {
  char protocol_name[10];
  char protocol_version[10];
  char status_code[4];
  char status_message[50];
} Response_firstLine;

typedef struct {
char method[10];
char path[50];
char protocol_name[10];
char protocol_version[10];
} Request_firstLine;

static void __destructor(T *self);
static void __config(T *self, HTTP_Parser_config *config);
static void* __parse(T *self, char*input);

static JSON_Map* _$extract_headers(const char *rawResponse);
static char *_$copy_str(char *start, char separator);
static Response_firstLine _$extract_response_status(const char*response);
static Request_firstLine _$extract_request_status(const char*request);
static void* _$parse_request(T *self, char*input);
static void* _$parse_response(T *self, char*input);

T *HTTP_parser_constructor() {
  T *self = malloc(sizeof(T));
  self->destructor = __destructor;
  self->parse = __parse;
  self->config = __config;
  Private *private = malloc(sizeof(Private));
  private->jsonBody = false;
  private->type = HTTP_Parser_response;
  self->__private = private;
  return self;
}

static void __destructor(T *self) { free(self); }

static void __config(T *self, HTTP_Parser_config *config){
  Private * private = self->__private;
  if(config->jsonBody){
    private->jsonBody = config->jsonBody;
  }
  if(config->type){
    private->type = config->type;
  }
}

static void* __parse(T *self, char*input){
  if(input == NULL){
    return NULL;
  }
  Private * private = self->__private;
  HTTP_Parser_type type = private->type;
  switch (type) {
    case HTTP_Parser_request:
      return _$parse_request(self, input);
    case HTTP_Parser_response:
      return _$parse_response(self, input);
  }
}

static JSON_Map* _$extract_headers(const char *rawResponse) {
  JSON_Map *headers = JSON_map_constructor(25);
  char *token;
  char *rest = strdup(rawResponse);
  int index = 0;
  int max_headers = 50;
  bool firstLine = true;

  while ((token = strtok_r(rest, "\n", &rest)) != NULL && index < max_headers) {
    if (firstLine) {
    firstLine = false;
      continue;
    }
    if(token[0] == '\r')break;

    char *colon = strchr(token, ':');
    if (colon != NULL) {
      char *header = _$copy_str(token, ':');
      char *value = _$copy_str(colon + 2, '\r');
      JSON_Map_Entry item ={.key=header,.type=JSON_t_string,.value=value};
      headers->push(headers, item);
      index++;
      free(header);
    }
  }
  return headers;
}

char *_$copy_str(char *start, char separator) {
  char *end = strchr(start, separator);
  if (end != NULL) {
    size_t length = end - start;
    char *copy = (char *)malloc((length + 1) * sizeof(char));
    if (copy != NULL) {
      strncpy(copy, start, length);
      copy[length] = '\0';
    } else {
      printf("Memory allocation failed.\n");
    }
    return copy;
  }
  return NULL;
}

static Response_firstLine _$extract_response_status(const char*response){
    Response_firstLine out = {0};
    const char *newlinePos = strchr(response, '\r');
    
    char *firstLine;
    if (newlinePos != NULL) {
        size_t firstLineLength = newlinePos - response;
        firstLine = malloc(firstLineLength + 1); // +1 for null terminator
        if (firstLine != NULL) {
            strncpy(firstLine, response, firstLineLength);
            firstLine[firstLineLength] = '\0'; // Null-terminate the string
        } else {
            printf("Memory allocation failed\n");
            return out;
        }
    } else {
        // Handle if there's no newline character in the response
        printf("No newline character found\n");
        return out;
    }

    sscanf(firstLine, "%9[^/]/%9s %9s %49[^\n]", out.protocol_name,
           out.protocol_version,
           out.status_code,
           out.status_message
           );

  free(firstLine);

    return out;
}

static Request_firstLine _$extract_request_status(const char*request){
    Request_firstLine out = {0};
    const char *newlinePos = strchr(request, '\r');
    
    char *firstLine;
    if (newlinePos != NULL) {
        size_t firstLineLength = newlinePos - request;
        firstLine = malloc(firstLineLength + 1); // +1 for null terminator
        if (firstLine != NULL) {
            strncpy(firstLine, request, firstLineLength);
            firstLine[firstLineLength] = '\0'; // Null-terminate the string
        } else {
            printf("Memory allocation failed\n");
            return out;
        }
    } else {
        // Handle if there's no newline character in the response
        printf("No newline character found\n");
        return out;
    }

  free(firstLine);
  return out;
}
static void* _$parse_response(T *self, char*response){
  (void)(self);
  // Find the first occurrence of two new lines, this separates headers and body
  char *separator = strstr(response, "\r\n\r\n");
  if (separator == NULL) {
    LOG_ERROR("Could not find separator between headers and body\n");
    return NULL;
  }

  JSON_Map *map = JSON_map_constructor(25);
  JSON_Map *headers = _$extract_headers(response);
  char * transfer_encoding = headers->get(headers,KEY(HTTP_RK_Transfer_Encoding)).value;
  Response_firstLine firstLine = _$extract_response_status(response);
  JSON_Map_Entry protocol_Name ={.key=KEY(HTTP_RK_Protocol_Name),.type=JSON_t_string,.value=strdup(firstLine.protocol_name)};
  map->push(map, protocol_Name);
  JSON_Map_Entry version = {.key=KEY(HTTP_RK_Protocol_Version),.type=JSON_t_string,.value=strdup(firstLine.protocol_version)};
  map->push(map, version);
  JSON_Map_Entry code = {.key=KEY(HTTP_RK_Status_Code),.type=JSON_t_string,.value=strdup(firstLine.status_code)};
  map->push(map, code);
  JSON_Map_Entry message = {.key=KEY(HTTP_RK_Status_Message),.type=JSON_t_string,.value=strdup(firstLine.status_message)};
  map->push(map, message);
  JSON_Map_Entry head = {.key=KEY(HTTP_RK_Headers),.type=JSON_t_map,.value=headers};
  map->push(map, head);
  JSON_Map_Entry body;
  int extra = transfer_encoding != NULL && strcmp(transfer_encoding,"chunked") == 0 
    ? 4 
    : 6;
  body = (JSON_Map_Entry){.key=KEY(HTTP_RK_Body),.type=JSON_t_string,.value=strdup(separator + extra)};
  map->push(map, body);
  return map;
}

static void* _$parse_request(T *self, char*request){
  (void)(self);
  // Find the first occurrence of two new lines, this separates headers and body
  char *separator = strstr(request, "\r\n\r\n");
  if (separator == NULL) {
    LOG_ERROR("Could not find separator between headers and body\n");
    return NULL;
  }

  JSON_Map *map = JSON_map_constructor(25);
  JSON_Map *headers = _$extract_headers(request);
  Request_firstLine firstLine = _$extract_request_status(request);
  JSON_Map_Entry name ={.key=KEY(HTTP_RK_Protocol_Name),.type=JSON_t_string,.value=strdup(firstLine.protocol_name)};
  map->push(map, name);
  JSON_Map_Entry version ={.key=KEY(HTTP_RK_Protocol_Version),.type=JSON_t_string,.value=strdup(firstLine.protocol_version)};
  map->push(map, version);
  JSON_Map_Entry method = {.key=KEY(HTTP_RK_Method_Name),.type=JSON_t_string,.value=strdup(firstLine.method)};
  map->push(map, method);
  JSON_Map_Entry path ={.key=KEY(HTTP_RK_Path),.type=JSON_t_string,.value=strdup(firstLine.path)};
  map->push(map, path);
  JSON_Map_Entry head={.key=KEY(HTTP_RK_Headers),.type=JSON_t_map,.value=headers};
  map->push(map, head);
  JSON_Map_Entry body = {.key=KEY(HTTP_RK_Body),.type=JSON_t_string,.value=strdup(separator + 4)};
  map->push(map, body);
  return map;
}

#undef T
