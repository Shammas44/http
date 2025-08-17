#ifndef HTTPSRESPONSE_KEYS_HTTP_H
#define HTTPSRESPONSE_KEYS_HTTP_H

typedef enum {
  HTTP_RK_Protocol_Name,
  HTTP_RK_Protocol_Version,
  HTTP_RK_Status_Code,
  HTTP_RK_Status_Message,
  HTTP_RK_Headers,
  HTTP_RK_Body,
  HTTP_RK_Content_Type,
  HTTP_RK_Content_Length,
  HTTP_RK_Method_Name,
  HTTP_RK_Path,
  HTTP_RK_Connection,
  HTTP_RK_Upgrade,
  HTTP_RK_Sec_WebSocket_Key,
  HTTP_RK_Sec_WebSocket_Version,
  HTTP_RK_Transfer_Encoding
} HTTP_ResponseKey;


static char *httpsresponsekeys[]={
"protocol_name",
"protocol_version",
"status_code",
"status_message",
"headers",
"body",
"Content-Type",
"Content-Length",
"method_name",
"path",
"Connection",
"Upgrade",
"Sec-WebSocket-Key",
"Sec-WebSocket-Version",
"Transfer-Encoding",
};

#define KEY(index) \
({ \
  char* _key = httpsresponsekeys[index]; \
  _key; \
})

#endif
