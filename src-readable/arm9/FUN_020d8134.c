// FUN_020d8134 - readable. matched: src/arm9/FUN_020d8134.c
/* Format a signed integer value as decimal text and insert it into a server's key-value table. */
#include "psz_upper_v3.h"

s32 SbServer_AddIntKeyValue(void *server, s32 key_name, s32 int_val)
{
    char text_buf[SB_INT_BUF_LEN];
    Upper_SprintfInt(text_buf, g_SbIntFormat, int_val);
    return SbServer_AddKeyValue(server, key_name, text_buf);
}
