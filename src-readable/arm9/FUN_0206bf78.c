// FUN_0206bf78 - readable. matched: src/arm9/FUN_0206bf78.c
/* Return the byte length of a NUL-terminated ASCII string. */
#include "psz_nitro_arm_v3.h"

u32 STD_GetStringLength(const s8 *str)
{
    u32 byte_len = 0;
    while (str[byte_len])
        byte_len++;
    return byte_len;
}
