// FUN_02055b28 - readable. matched: src/arm9/FUN_02055b28.c
/* Halt the system if Game Card access has not been enabled. */
#include "psz_nitro_arm_v3.h"

void CARD_CheckEnabled(void)
{
    if (!CARD_IsEnabled())
        OS_Terminate();
}
