// FUN_0206763c - readable. matched: src/arm9/FUN_0206763c.c
/* Read the current high boundary address for the specified OS memory arena. */
#include <psz_nitro_arm_v2.h>

u32 OS_GetArenaHi(u32 arena_id)
{
    return OS_ARENA_HI_READ(arena_id);
}
