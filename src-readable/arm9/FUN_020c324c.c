// FUN_020c324c - readable. matched: src/arm9/FUN_020c324c.c
/* Validate 2D resource slot and draw a sprite command with fixed-point Z depth translation. */
#include "psz_upper_v7.h"

void Render2d_DrawSpriteScaledZ(UpperSpriteDrawCmd *cmd, s32 slot_idx)
{
    UpperRes2dDrawAsset *asset;
    void *cell_data;
    if (!Res2dMgr_IsSlotReady(Res2dMgr_GetInstance(), slot_idx))
        return;
    if (!g_Render2dFlags[1])
        return;
    asset = Res2dMgr_GetSlotAsset(Res2dMgr_GetInstance(), slot_idx);
    if (!asset)
        return;
    cell_data = NnsG2d_GetCellDataByIdx(asset->cell_bank, cmd->cell_index);
    if (!cell_data)
        return;
    NnsG2d_SetRendererImageProxy(g_Render2dPipeline, asset->char_proxy, asset->pal_proxy);
    NnsG2d_PushMtx();
    NnsG2d_SetTranslateZ(cmd->pos_x, cmd->pos_y, UPPER7_TO_U32(cmd->depth_or_prio) << 12);
    NnsG2d_DrawCell(cell_data);
    NnsG2d_PopMtx();
}
