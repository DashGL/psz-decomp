// FUN_02067804 - readable. matched: src/arm9/FUN_02067804.c
/* Write the low boundary address for the specified OS memory arena. */
#include <psz_nitro_arm_v2.h>

void OS_SetArenaLo(u32 arena_id, u32 lo_addr)
{
    OS_ARENA_LO_SLOT(arena_id) = lo_addr;
}
