// FUN_02066154 - readable. matched: src/arm9/FUN_02066154.c
/* Acquire the shared Game Card bus spin-lock word. */
#include <psz_nitro_arm_v2.h>

s32 OS_LockCard(u32 lock_id)
{
    return OS_LockByWord(lock_id, OS_LOCK_WORD_PTR(HW_CARD_LOCK_BUF_ADDR), g_OSCardLockCb);
}
