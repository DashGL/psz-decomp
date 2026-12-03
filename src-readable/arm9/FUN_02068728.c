// FUN_02068728 - readable. matched: src/arm9/FUN_02068728.c
/* Halt the ARM9 processor permanently in an interrupt-disabled infinite wait loop. */
#include <psz_nitro_arm_v2.h>

void OS_Terminate(void)
{
    for (;;) {
        OS_DisableInterrupts();
        OS_Halt();
    }
}
