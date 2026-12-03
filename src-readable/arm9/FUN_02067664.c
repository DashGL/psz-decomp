// FUN_02067664 - readable. matched: src/arm9/FUN_02067664.c
/* Return the default upper boundary address for the requested ARM9 memory arena ID. */
#include "psz_nitro_arm_v5.h"

u32 OS_GetInitArenaHi(u32 arena_id)
{
    switch (arena_id) {
    case OS_ARENA_MAIN:
        return OS_ARENA_MAIN_HI_INIT;
    case OS_ARENA_MAINEX:
        if (!g_OsArenaInit.ext_arena_flag || (OS_GetConsoleType(g_OsArenaInit.ext_arena_flag) & 3) == 1)
            return 0;
        return OS_ARENA_MAINEX_HI_INIT;
    case OS_ARENA_ITCM:
        return OS_ARENA_ITCM_HI_INIT;
    case OS_ARENA_DTCM: {
        u32 irq_stack_lo = g_OsDtcmBase + OS_ARENA_DTCM_STACK_OFFSET - g_OsIrqStackSizeSym;
        u32 sys_stack_lo;
        if (g_OsMainStackSizeSym == 0) {
            sys_stack_lo = g_OsDtcmBase;
            if (sys_stack_lo < g_OsDtcmBssEnd)
                sys_stack_lo = g_OsDtcmBssEnd;
        } else if (g_OsMainStackSizeSym < 0)
            sys_stack_lo = g_OsDtcmBssEnd - g_OsMainStackSizeSym;
        else
            sys_stack_lo = irq_stack_lo - g_OsMainStackSizeSym;
        return sys_stack_lo;
    }
    case OS_ARENA_SHARED:
        return OS_ARENA_SHARED_HI_INIT;
    case OS_ARENA_WRAM_MAIN:
        return OS_ARENA_WRAM_MAIN_HI_INIT;
    default:
        return 0;
    }
}
