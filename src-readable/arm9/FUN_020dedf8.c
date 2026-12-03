// FUN_020dedf8 - readable. matched: src/arm9/FUN_020dedf8.c
/* Insert a formatted "Label: Value\r\n" header line ahead of the HTTP request header terminator. */
#include "psz_upper_v9.h"

s32 DwcHttp_AddHeaderItem(DwcHttpWork *http, const char *label, const char *value)
{
    s32 insert_len;
    s32 val_len;
    s32 fmt_len;
    s32 label_len = 0;
    DwcHttpDynBuf *buf = &http->req_buf;
    s32 free_bytes;
    val_len = Upper9_StrLen(value);
    fmt_len = Upper9_StrLen(g_DwcHttpHeaderFmt);
    label_len = Upper9_StrLen(label);
    insert_len = val_len + ((fmt_len - 4) + label_len);
    free_bytes = buf->limit.cap - buf->pos.len;
    if (insert_len + 1 > free_bytes) {
        if (!DwcHttp_GrowBuffer(http, buf, insert_len - free_bytes + 1))
            return 1;
    }
    {
        char *hdr_end = Upper9_StrStr(buf->base, g_DwcHttpCrLfCrLf);
        char *insert_at = hdr_end + 2;
        char saved_ch = hdr_end[2];
        s32 tail_len = Upper9_StrLen(insert_at);
        s32 bytes_out;
        Upper9_MemMove(insert_at + insert_len, insert_at, tail_len + 1);
        bytes_out = Upper9_OsSNPrintf(insert_at, insert_len + 1, g_DwcHttpHeaderFmt, label, value);
        insert_at[bytes_out] = saved_ch;
        buf->pos.len += insert_len;
    }
    return 0;
}
