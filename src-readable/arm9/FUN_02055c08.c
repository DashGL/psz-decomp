// FUN_02055c08 - readable. matched: src/arm9/FUN_02055c08.c
/* Acquire exclusive CARD ROM bus ownership for the given OS lock ID. */
#include "psz_nitro_arm_v4.h"

u32 CARD_LockRom(void *lock_id)
{
    CARDi_LockResource(lock_id, CARD_TARGET_ROM);
    return OS_LockCard(lock_id);
}
