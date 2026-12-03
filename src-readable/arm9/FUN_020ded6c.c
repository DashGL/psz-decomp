// FUN_020ded6c - readable. matched: src/arm9/FUN_020ded6c.c
/* Allocate the HTTP send buffer and format the initial POST or GET request line with host/path. */
#include "psz_upper_v8.h"

s32 DwcHttp_BuildRequestLine(DwcHttpWork *http)
{
    DwcHttpBuffer *send_buf = &http->send_buf;
    const char *req_fmt = http->method == 0 ? g_DwcHttpPostFmt : g_DwcHttpGetFmt;
    s32 total_len = Upper8_StrLen(http->host);
    total_len += UPPER8_TO_S32(Upper8_StrLen(req_fmt) - 4 + Upper8_StrLen(http->path));
    if (DwcHttp_AllocBuffer(http, &http->send_buf, total_len + DWC_HTTP_REQ_HEADROOM) != 1)
        return 1;
    send_buf->cursor += Upper8_OsSNPrintf(send_buf->cursor, send_buf->size, req_fmt, http->path, http->host);
    return 0;
}
