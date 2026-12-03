// FUN_020c2544 - readable. matched: src/arm9/FUN_020c2544.c
/* Unpack a staged tile graphic, allocate a VRAM bank span, upload tiles, copy bank geometry, and free staging. */
#include "psz_game_v10.h"

#pragma opt_propagation off

void GfxRes_UploadBankAsset(G10GfxUploadJob *job)
{
    G10GfxResource *res;
    char *geom_src;
    void *vram_pool;

    G10_GfxInitTileProxy(job->res->tile_proxy);
    G10_GfxInitBankGeom(&job->res->geom);
    if (job->pending) {
        G10GfxPayloadHdr *tiles;
        if (G10_GfxUnpackTiles(job->res->staging_buf, G10_AS_VOID_PTR(&job->res->tiles)))
            job->uploaded = 1;
        else if (job->res->staging_buf) {
            psz_delete_array(job->res->staging_buf);
            job->res->staging_buf = 0;
        }
        tiles = job->res->tiles;
        DC_FlushRange(tiles->data_ptr, tiles->data_size);
        {
            u32 bank_idx = job->bank_idx;
            char *bank_tbl = G10_GfxBankTablePtr;
            job->res->meta = G10_BANK_META_AT(bank_tbl, bank_idx);
        }
        res = job->res;
        vram_pool = G10_GfxGetVramPool();
        job->vram_node = G10_AS_U32_PTR(G10_GfxAllocVramSpan(vram_pool, G10_AS_INT(job->bank_idx), res->tiles->data_size, res->meta->align_val));
        res = job->res;
        G10_GfxLoadToVram(res->tiles, *job->vram_node, G10_AS_INT(job->bank_idx), res->tile_proxy);
        {
            char **tbl_ptr = &G10_GfxBankTablePtr;
            u32 bank_idx = job->bank_idx;
            char *geom_base = G10_BANK_GEOM_BASE(tbl_ptr);
            u32 geom_off = bank_idx * sizeof(G10GfxBankGeom);
            geom_src = geom_base + geom_off;
            res = job->res;
            G10_COPY_BANK_GEOM(res, geom_src, geom_base, geom_off);
        }
    }
    if (job->res->staging_buf) {
        psz_delete_array(job->res->staging_buf);
        job->res->staging_buf = 0;
    }
}
