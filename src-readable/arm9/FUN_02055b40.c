// FUN_02055b40 - readable. matched: src/arm9/FUN_02055b40.c
/* Enable or disable DS Game Card access globally. */
#include "psz_nitro_arm_v3.h"

void CARD_Enable(s32 enable)
{
    g_CardEnabled = enable;
}
