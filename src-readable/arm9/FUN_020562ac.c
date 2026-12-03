// FUN_020562ac - readable. matched: src/arm9/FUN_020562ac.c
/* Return the total byte capacity of the identified Game Card backup device. */
#include "psz_nitro_arm_v3.h"

s32 CARD_GetBackupTotalSize(void)
{
    return g_CardCommon.info_words[7];
}
