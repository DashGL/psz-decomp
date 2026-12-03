// FUN_02065e8c - readable. matched: src/arm9/FUN_02065e8c.c
/* Write top and bottom canary words to the DTCM interrupt stack bounds. */
#include <psz_nitro_arm_v2.h>

void OS_SetIrqStackChecker(void)
{
    OS_IRQ_STACK_SET_CHECKERS();
}
