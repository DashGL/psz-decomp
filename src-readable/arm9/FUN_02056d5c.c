// FUN_02056d5c - readable. matched: src/arm9/FUN_02056d5c.c
/* Return whether a DS Game Card pull-out event has been detected. */
#include "psz_nitro_arm_v3.h"

s32 CARD_IsPulledOut(void)
{
    return g_CardPulledOutFlag;
}
