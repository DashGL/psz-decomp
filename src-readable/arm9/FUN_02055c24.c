// FUN_02055c24 - readable. matched: src/arm9/FUN_02055c24.c
/* Release exclusive CARD ROM bus ownership for the given OS lock ID. */
#include "psz_nitro_arm_v4.h"

void CARD_UnlockRom(u32 *lock_id)
{
    OS_UnlockCard(N4_U32(lock_id));
    CARDi_UnlockResource(N4_U32(lock_id), CARD_TARGET_ROM);
}
