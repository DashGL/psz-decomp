// FUN_02066ef4 - readable. matched: src/arm9/FUN_02066ef4.c
/* Cache and return the retail 4MB Nitro DS console type bitmask. */
#include <psz_nitro_arm_v2.h>

u32 OS_GetConsoleType(void)
{
    g_OSConsoleType = OS_CONSOLE_NITRO_RETAIL_4MB;
    return OS_CONSOLE_NITRO_RETAIL_4MB;
}
