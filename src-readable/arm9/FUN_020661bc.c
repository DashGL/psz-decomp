// FUN_020661bc - readable. matched: src/arm9/FUN_020661bc.c
/* Read the current owner lock ID stored in an OSLockWord. */
#include <psz_nitro_arm_v2.h>

u16 OS_ReadOwnerOfLockWord(const OSLockWord *lockp)
{
    return lockp->owner_id;
}
