// FUN_020c2cdc - readable. matched: src/arm9/FUN_020c2cdc.c
/* Commit BG screen, palette, and character data to hardware, cache sizes, and release slots. */
#include <psz_engine_v4.h>

void G2dBgLayerData_CommitToHw(G2dBgLayerData *bg_data)
{
    NNS_G2dBGSetup(
        bg_data->bg_id, bg_data->scr_res, bg_data->pltt_res, bg_data->char_res,
        bg_data->char_offset, bg_data->pltt_offset,
        bg_data->vram_scr_addr, bg_data->vram_pltt_addr);
    bg_data->scr_bytes = bg_data->scr_res->data_bytes;
    bg_data->pltt_bytes = bg_data->pltt_res->data_bytes;
    G2dResMgr_ReleaseBgResources(G2dResMgr_GetInstance(), bg_data->res_hdr);
}
