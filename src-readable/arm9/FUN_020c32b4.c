// FUN_020c32b4 - readable. matched: src/arm9/FUN_020c32b4.c
/* Validate 2D resource handle and draw a sprite command at its stored position and priority. */
#include "psz_upper_v7.h"

void Render2d_DrawSpriteCmd(UpperSpriteDrawCmd *cmd, u32 slot_handle)
{
    UpperRes2dDrawAsset *asset;
    void *cell_data;
    if (slot_handle == ~0u)
        return;
    if (!Res2dMgr_IsSlotReady(Res2dMgr_GetInstance(), slot_handle))
        return;
    if (!g_Render2dFlagsAlt[1])
        return;
    asset = Res2dMgr_GetSlotAsset(Res2dMgr_GetInstance(), slot_handle);
    if (!asset)
        return;
    cell_data = NnsG2d_GetCellDataByIdx(asset->cell_bank, cmd->cell_index);
    if (!cell_data)
        return;
    NnsG2d_SetRendererImageProxy(g_Render2dPipeline, asset->char_proxy, asset->pal_proxy);
    NnsG2d_SetTranslate(cmd->pos_x, cmd->pos_y, cmd->depth_or_prio);
    NnsG2d_DrawCell(cell_data);
}
