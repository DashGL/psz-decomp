// FUN_0206bfa0 - readable. matched: src/arm9/FUN_0206bfa0.c
/* Format a variadic string into dst_buf via STD_TVSPrintf. */
#include "psz_nitro_arm_v3.h"

s32 STD_TSPrintf(s32 dst_buf, const char *fmt, ...)
{
    return STD_TVSPrintf(dst_buf, fmt, NITRO_VA_START(fmt));
}
