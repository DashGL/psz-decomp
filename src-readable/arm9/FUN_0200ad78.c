// FUN_0200ad78 - readable. matched: src/arm9/FUN_0200ad78.c
/* Write *len_ptr bytes from a buffer to the console output one character at a time. */
#include <psz_sdk_arm_v3.h>

s32 MSL_ConsoleWriteBuf(s32 handle, char *buf, u32 *len_ptr)
{
    u32 idx = 0;
    u32 total = *len_ptr;

    for (; idx < total; idx++)
        MSL_ConsolePutChar(buf + idx);
    return 0;
}
