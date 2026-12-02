// FUN_020c3388 - readable. matched: src/arm9/FUN_020c3388.c
/* Draw a 2D OAM cell with translation and optional LUT rotation when OAM rendering is enabled. */
#include <psz_engine_v5.h>

void OamRenderer_DrawRotatedCell(G2dOamItem *oam_item, G2dOamResource *res_pack)
{
    void *cell_data;
    s32 rot_angle;

    if (!g_G2dDisplayFlags.oam_enabled)
        return;
    cell_data = NNS_G2dGetCellDataByIdx(res_pack->cell_bank, oam_item->cell_idx);
    if (!cell_data)
        return;
    NNS_G2dBeginRendering(g_G2dOamRenderer, res_pack->image_proxy, res_pack->palette_proxy);
    NNS_G2dPushMtx();
    NNS_G2dTranslate(oam_item->pos_x, oam_item->pos_y, 0);
    rot_angle = oam_item->rot_angle;
    if (rot_angle) {
        s32 lut_idx = ENG5_ANGLE_TO_LUT(rot_angle);

        NNS_G2dRotZ(g_SinCosLut[2 * lut_idx], g_SinCosLut[2 * lut_idx + 1]);
    }
    NNS_G2dDrawCell(cell_data);
    NNS_G2dPopMtx();
}
