// FUN_020c331c - readable. matched: src/arm9/FUN_020c331c.c
/* Validate 2D resource slot and draw the requested cell index at the given X/Y coordinates. */
#include "psz_upper_v7.h"

void Render2d_DrawCellAt(u32 cell_index, u32 pos_x, u32 pos_y, s32 slot_idx)
{
    UpperRes2dDrawAsset *asset;
    void *cell_data;
    if (slot_idx == -1)
        return;
    if (!Res2dMgr_IsSlotReady(Res2dMgr_GetInstance(), slot_idx))
        return;
    if (!g_Render2dFlags[1])
        return;
    asset = Res2dMgr_GetSlotAsset(Res2dMgr_GetInstance(), slot_idx);
    if (!asset)
        return;
    cell_data = NnsG2d_GetCellDataByIdx(asset->cell_bank, cell_index);
    if (!cell_data)
        return;
    NnsG2d_SetRendererImageProxy(g_Render2dPipeline, asset->char_proxy, asset->pal_proxy);
    NnsG2d_SetTranslate(pos_x, pos_y, 0);
    NnsG2d_DrawCell(cell_data);
}
