// FUN_020675d0 - readable. matched: src/arm9/FUN_020675d0.c
/* Initialize the extended main RAM arena bounds and configure its MPU protection regions. */
#include <psz_nitro_arm_v2.h>

void OS_InitArenaEx(void)
{
    OS_SetArenaHi(OS_ARENA_MAINEX, OS_GetInitArenaHi(OS_ARENA_MAINEX));
    OS_SetArenaLo(OS_ARENA_MAINEX, OS_GetInitArenaLo(OS_ARENA_MAINEX));
    if (!g_OSArenaConfig.extended_main_enabled ||
        (OS_GetConsoleType() & OS_CONSOLE_SIZE_MASK) == OS_CONSOLE_SIZE_4MB) {
        OS_SetProtectionRegion1(OS_MAIN_ARENA_EX_LO_ADDR);
        OS_SetProtectionRegion2(OS_ARENA_MAINEX_PROT_ADDR);
    }
}
