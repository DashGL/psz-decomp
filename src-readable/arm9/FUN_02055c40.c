// FUN_02055c40 - readable. matched: src/arm9/FUN_02055c40.c
/* Acquire exclusive lock on the Game Card backup bus for the specified lock ID. */
#include "psz_nitro_arm_v3.h"

void CARD_LockBackup(void *lock_id)
{
    CARDi_LockResource(lock_id, CARD_LOCK_MODE_BACKUP);
}
