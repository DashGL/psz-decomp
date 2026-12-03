// FUN_02059cac - readable. matched: src/arm9/FUN_02059cac.c
/* Initialize the NitroSDK file system once using the given default DMA channel. */
#include "psz_nitro_arm_v3.h"

void FS_Init(u32 default_dma_no)
{
    if (g_FsInitialized)
        return;
    g_FsInitialized = 1;
    FSi_InitRom(default_dma_no);
}
