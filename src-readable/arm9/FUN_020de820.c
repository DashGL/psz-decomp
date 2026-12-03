// FUN_020de820 - readable. matched: src/arm9/FUN_020de820.c
/* Append "Connection: close" and, when a request body is present, "Content-Length" HTTP headers. */
#include "psz_upper_v8.h"

s32 DwcHttp_AddDefaultHeaders(DwcHttpWork *http)
{
    char len_buf[DWC_HTTP_CONTENT_LEN_BUF];
    s32 body_len;
    if (DwcHttp_AddHeader(http, g_DwcHttpHdrConnection, g_DwcHttpValClose))
        return 1;
    body_len = Upper8_StrLen(Upper8_StrStr(http->send_buf.base, g_DwcHttpCrLfCrLf) + DWC_HTTP_CRLFCRLF_LEN);
    if (body_len) {
        Upper8_OsSNPrintf(len_buf, DWC_HTTP_CONTENT_LEN_MAX, g_DwcHttpIntFmt, body_len);
        if (DwcHttp_AddHeader(http, g_DwcHttpHdrContentLen, len_buf))
            return 1;
    }
    return 0;
}
