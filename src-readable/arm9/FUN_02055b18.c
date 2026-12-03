// FUN_02055b18 - readable. matched: src/arm9/FUN_02055b18.c
/* Return whether DS Game Card access is currently enabled. */
#include "psz_nitro_arm_v3.h"

s32 CARD_IsEnabled(void)
{
    return g_CardEnabled;
}
