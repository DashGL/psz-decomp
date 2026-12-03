// FUN_02055bb8 - readable. matched: src/arm9/FUN_02055bb8.c
/* Return the result code from the active Game Card operation descriptor. */
#include "psz_nitro_arm_v3.h"

s32 CARD_GetResultCode(void)
{
    return g_CardCommon.info_words[0];
}
