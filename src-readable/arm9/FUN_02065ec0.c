// FUN_02065ec0 - readable. matched: src/arm9/FUN_02065ec0.c
/* Initialize the ARM9/ARM7 shared spinlock area and configure EXMEMCNT for card and cartridge access. */
#include "psz_nitro_arm_v5.h"

void OS_InitLock(void)
{
    static s32 s_os_lock_initialized = 0;
    N5VLockWordPtr lock_word;
    if (s_os_lock_initialized)
        return;
    s_os_lock_initialized = 1;
    lock_word = N5_HW_LOCK_SHARED_WORD;
    lock_word->lock_flag = 0;
    OSi_LockByWord(OS_LOCK_INIT_ID_STAGE1, lock_word, 0);
    while (lock_word->extension)
        SVC_WaitByLoop(OS_LOCK_SPIN_CYCLES);
    N5_HW_LOCK_ID_FLAG_MAIN = ~0u;
    N5_HW_LOCK_ID_FLAG_SUB = ~0u << 16;
    MI_CpuFill32(0, N5_HW_LOCK_WORD_AREA, OS_LOCK_WORD_AREA_BYTES);
    N5_REG_EXMEMCNT |= OS_EXMEMCNT_CARD_ARM7;
    N5_REG_EXMEMCNT |= OS_EXMEMCNT_CTRDG_ARM7;
    OSi_UnlockByWord(OS_LOCK_INIT_ID_STAGE1, lock_word, 0);
    OSi_LockByWord(OS_LOCK_INIT_ID_STAGE2, lock_word, 0);
}
