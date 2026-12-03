// FUN_020d6770 - readable. matched: src/arm9/FUN_020d6770.c
/* Append a NUL-terminated string to a QR2 packet buffer, truncating to remaining space. */
#include "psz_upper_v5.h"

s32 Qr2_BufferAddString(Qr2Buffer *buf, const char *str)
{
    s32 copy_len = Upper5_StrLen(str) + 1;
    s32 remaining = QR2_BUFFER_CAPACITY - buf->len;
    if (copy_len > remaining)
        copy_len = remaining;
    if (copy_len <= 0)
        return 0;
    Upper5_MemCpy(buf->data + buf->len, str, copy_len);
    buf->len += copy_len;
    buf->data[buf->len - 1] = 0;
    return 1;
}
