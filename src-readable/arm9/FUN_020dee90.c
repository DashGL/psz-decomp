// FUN_020dee90 - readable. matched: src/arm9/FUN_020dee90.c
/* Append a URL-form key and Base64-encoded value onto the HTTP POST request buffer, growing as needed. */
#include "psz_upper_v9.h"

s32 DwcHttp_AddPostBase64Item(DwcHttpWork *http, const char *label, const void *data, s32 data_len)
{
    DwcHttpDynBuf *buf = &http->req_buf;
    const char *fmt = (http->post_item_count == 0) ? g_DwcHttpPostFirstFmt : g_DwcHttpPostNextFmt;
    s32 b64_len;
    s32 fmt_len;
    s32 label_len;
    http->post_item_count++;
    b64_len = Dwc_Base64Encode(data, data_len, 0, 0);
    fmt_len = Upper9_StrLen(fmt);
    label_len = Upper9_StrLen(label);
    {
        s32 total_need = b64_len + (fmt_len - 2 + label_len);
        char *cursor = buf->pos.cur;
        s32 free_bytes = buf->limit.end - cursor;
        if (total_need > free_bytes) {
            if (!DwcHttp_GrowBuffer(http, buf, total_need - free_bytes + 1))
                return 1;
            cursor = buf->pos.cur;
            free_bytes = buf->limit.end - cursor;
        }
        buf->pos.cur += Upper9_OsSNPrintf(cursor, free_bytes, fmt, label);
        if (Dwc_Base64Encode(data, data_len, buf->pos.cur, buf->limit.end - buf->pos.cur - 1) < 0)
            return 1;
        buf->pos.cur += b64_len;
        *buf->pos.cur = 0;
    }
    return 0;
}
