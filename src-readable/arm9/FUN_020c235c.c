// FUN_020c235c - readable. matched: src/arm9/FUN_020c235c.c
/* Load a .NCLR palette file for a sprite record, flush cache, upload to VRAM, and free raw data. */
#include "psz_upper_v7.h"

void Res2d_LoadSpritePalette(void *res_owner, UpperSpriteRecord *record, u32 vram_slot, const char *base_path)
{
    void *raw_alloc;
    UpperPaletteData *pal_data;
    NnsG2d_InitPaletteProxy(record->vram_proxy);
    crt_strncpy(g_Res2dPathScratch, base_path, UPPER_RES2D_PATH_MAX);
    Upper7_StrNCat(g_Res2dPathScratch, g_ExtNclrA, UPPER_RES2D_PATH_MAX);
    raw_alloc = Res2d_LoadAndParsePalette(res_owner, &record->pal_data, g_Res2dPathScratch);
    pal_data = record->pal_data;
    DC_FlushRange(pal_data->pixel_buf, pal_data->byte_size);
    NnsG2d_LoadPalette(record->pal_data, 0, vram_slot, record->vram_proxy);
    if (raw_alloc)
        psz_delete_array(raw_alloc);
}
