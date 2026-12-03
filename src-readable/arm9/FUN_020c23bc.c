// FUN_020c23bc - readable. matched: src/arm9/FUN_020c23bc.c
/* Load a .NCLR palette file into an indexed palette bank slot, upload to VRAM, and free raw data. */
#include "psz_upper_v7.h"
#pragma opt_propagation off

void Res2d_LoadIndexedPalette(UpperPaletteBank *bank, const char *base_path, s32 slot_idx)
{
    u8 *proxies = bank->vram_proxies;
    s32 proxy_off = slot_idx * 20;
    const char *pal_ext;
    void *raw_alloc;
    UpperPaletteData **pal_ptrs;
    NnsG2d_InitPaletteProxy(proxies + proxy_off);
    pal_ext = g_ExtNclrB;
    crt_strncpy(g_Res2dPathScratch, base_path, UPPER_RES2D_PATH_MAX);
    Upper7_StrNCat(g_Res2dPathScratch, pal_ext, UPPER_RES2D_PATH_MAX);
    pal_ptrs = bank->palettes;
    raw_alloc = Res2d_LoadAndParsePalette(bank, &pal_ptrs[slot_idx], g_Res2dPathScratch);
    DC_FlushRange(pal_ptrs[slot_idx]->pixel_buf, pal_ptrs[slot_idx]->byte_size);
    NnsG2d_LoadPalette(pal_ptrs[slot_idx], 0, slot_idx, proxies + proxy_off);
    if (raw_alloc)
        psz_delete_array(raw_alloc);
}
