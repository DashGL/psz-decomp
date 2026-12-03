// FUN_020d6750 - readable. matched: src/arm9/FUN_020d6750.c
/* Format a signed integer as decimal text and append it to a QR2 response buffer. */
#include "psz_upper_v3.h"

void Qr2_BufferAddInt(void *out_buf, s32 int_val)
{
    char text_buf[QR2_INT_BUF_LEN];
    Upper_SprintfInt(text_buf, g_Qr2IntFormat, int_val);
    Qr2_BufferAddString(out_buf, text_buf);
}
