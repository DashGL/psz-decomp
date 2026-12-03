// FUN_02066170 - readable. matched: src/arm9/FUN_02066170.c
/* Release the shared Game Card bus spin-lock word. */
#include <psz_nitro_arm_v2.h>

s32 OS_UnlockCard(u32 lock_id)
{
    return OS_UnlockByWord(lock_id, OS_LOCK_WORD_PTR(HW_CARD_LOCK_BUF_ADDR), g_OSCardUnlockCb);
}
