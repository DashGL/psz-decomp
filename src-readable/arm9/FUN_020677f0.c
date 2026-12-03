// FUN_020677f0 - readable. matched: src/arm9/FUN_020677f0.c
/* Write the high boundary address for the specified OS memory arena. */
#include <psz_nitro_arm_v2.h>

void OS_SetArenaHi(u32 arena_id, u32 hi_addr)
{
    OS_ARENA_HI_SLOT(arena_id) = hi_addr;
}
