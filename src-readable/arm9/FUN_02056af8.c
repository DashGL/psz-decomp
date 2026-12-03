// FUN_02056af8 - readable. matched: src/arm9/FUN_02056af8.c
/* Return the constant ARM9 entry address of the Game Card worker task thread. */
#include "psz_nitro_arm_v3.h"

s32 CARDi_GetTaskThreadEntryAddr(void)
{
    return CARD_TASK_THREAD_ADDR_CONST;
}
