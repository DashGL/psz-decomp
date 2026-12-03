// FUN_0205a248 - readable. matched: src/arm9/FUN_0205a248.c
/* Start an asynchronous CARD ROM read for the FS rom archive and return FS_RESULT_PROC_ASYNC. */
#include "psz_nitro_arm_v4.h"

s32 FSi_ReadRomCallback(void *file_arg, u32 dst_addr, u32 rom_offset, u32 len)
{
    CARD_ReadRomAsyncCore(g_FsRomWork.dma_channel, rom_offset, dst_addr, len,
        FSi_OnRomReadDoneAddr, file_arg, 1);
    return FS_RESULT_PROC_ASYNC;
}
