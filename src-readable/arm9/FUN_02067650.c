// FUN_02067650 - readable. matched: src/arm9/FUN_02067650.c
/* Read the current low boundary address for the specified OS memory arena. */
#include <psz_nitro_arm_v2.h>

u32 OS_GetArenaLo(u32 arena_id)
{
    return OS_ARENA_LO_READ(arena_id);
}
