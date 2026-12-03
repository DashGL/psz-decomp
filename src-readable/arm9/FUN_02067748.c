// FUN_02067748 - readable. matched: src/arm9/FUN_02067748.c
/* Return the default initial low boundary address for the specified OS memory arena. */
#include <psz_nitro_arm_v2.h>

u32 OS_GetInitArenaLo(u32 arena_id)
{
    switch (arena_id) {
    case OS_ARENA_MAIN:
        return OS_MAIN_ARENA_LO_ADDR;
    case OS_ARENA_MAINEX:
        if (!g_OSArenaConfig.extended_main_enabled ||
            (OS_GetConsoleType() & OS_CONSOLE_SIZE_MASK) == OS_CONSOLE_SIZE_4MB)
            return 0;
        return OS_ARENA_MAINEX_LO_DEFAULT;
    case OS_ARENA_ITCM:
        return OS_ARENA_ITCM_LO_DEFAULT;
    case OS_ARENA_DTCM:
        return OS_ARENA_DTCM_LO_DEFAULT;
    case OS_ARENA_SHARED:
        return OS_ARENA_SHARED_LO_DEFAULT;
    case OS_ARENA_WRAM_MAIN:
        return OS_ARENA_WRAM_MAIN_LO_DEFAULT;
    default:
        return 0;
    }
}
