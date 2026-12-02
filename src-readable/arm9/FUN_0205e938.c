// FUN_0205e938 - readable. matched: src/arm9/FUN_0205e938.c
/* Zero the 3D edge-color, fog, and shininess hardware tables via DMA or CPU fill. */
#include <psz_nns_g3d.h>

void G3X_ClearToonAndFogTables(void)
{
    s32 word_idx;

    if (g_GxDefaultDmaChannel != GX_DMA_NOT_USE) {
        MI_DmaFill32Async(g_GxDefaultDmaChannel, NNS3D_REG_EDGE_COLOR, 0, G3X_EDGE_COLOR_TABLE_SIZE, 0, 0);
        MI_DmaFill32(g_GxDefaultDmaChannel, NNS3D_REG_FOG_TABLE, 0, G3X_FOG_TABLE_SIZE);
    } else {
        NNS3D_CPU_CLEAR32(0, NNS3D_REG_EDGE_COLOR, G3X_EDGE_COLOR_TABLE_SIZE);
        NNS3D_CPU_CLEAR32(0, NNS3D_REG_FOG_TABLE, G3X_FOG_TABLE_SIZE);
    }
    for (word_idx = 0; word_idx < G3X_SHININESS_TABLE_WORDS; word_idx++)
        NNS3D_REG_SHININESS = 0;
}
