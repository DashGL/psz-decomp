// FUN_02056298 - readable. matched: src/arm9/FUN_02056298.c
/* Return the identified Game Card backup media type from the active backup descriptor. */
#include "psz_nitro_arm_v3.h"

s32 CARD_GetBackupType(void)
{
    return g_CardCommon.info_words[1];
}
