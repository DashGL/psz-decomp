// FUN_020c22a4 - readable. matched: src/arm9/FUN_020c22a4.c
/* Load paired palette and tile graphics resources into a VRAM bank span and initialize the tile proxy. */
#include "psz_game_v10.h"

void *GfxRes_LoadPairedToBank(void *loader, G10GfxResource *res, int bank, const char *base_path, const char *other_path)
{
    void *staging_buf;
    u32 *vram_node;
    char *path_buf = G10_GfxPathScratch;

    G10_GfxInitTileProxy(res->tile_proxy);
    G10_GfxInitBankGeom(&res->geom);
    G10_GfxLoadOtherAsset(loader, res, bank, other_path);
    crt_strncpy(path_buf, base_path, G10_GFX_PATH_MAX_LEN);
    G10_StrNCat(path_buf, G10_GfxExtPalette, G10_GFX_PATH_MAX_LEN);
    FsFile_LoadSyncOrDecompress(path_buf, res->pal_buf);
    if (res->pal_buf)
        G10_GfxUnpackPalette(res->pal_buf, &res->pal_proxy);
    crt_strncpy(path_buf, base_path, G10_GFX_PATH_MAX_LEN);
    G10_StrNCat(path_buf, G10_GfxExtTiles, G10_GFX_PATH_MAX_LEN);
    staging_buf = G10_GfxLoadAuxFile(loader, G10_AS_VOID_PTR(&res->tiles), path_buf);
    DC_FlushRange(res->tiles->data_ptr, res->tiles->data_size);
    vram_node = G10_AS_U32_PTR(G10_GfxAllocVramSpan(G10_GfxGetVramPool(), bank, res->tiles->data_size, res->meta->align_val));
    G10_GfxLoadToVram(res->tiles, *vram_node, bank, res->tile_proxy);
    if (staging_buf)
        psz_delete_array(staging_buf);
    return vram_node;
}
