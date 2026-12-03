// FUN_02087f98 - readable. matched: src/arm9/FUN_02087f98.c
/* Render a 3D billboard quad strip via the DS geometry engine with gauge-offset transform and texture parameters. */
#include "psz_game_v8.h"

void BillboardQuad_Draw3D(G8BillboardQuadObj *quad)
{
    MtxFx43 world_mtx;
    int cur_val, offset_a, offset_b;
    if (quad->visible_state != 1)
        return;
    G8_GX_RestoreMtxMode();
    G8_GX_MTX_PUSH = 0;
    G8_MTX_Copy33(&quad->rot_mtx, &world_mtx);
    world_mtx.m[3][0] = quad->pos.x;
    world_mtx.m[3][1] = quad->pos.y;
    world_mtx.m[3][2] = quad->pos.z;
    G8_GX_LoadMtx43(&world_mtx);
    cur_val = quad->gauge_cur;
    offset_a = (-2730 * cur_val) / 128;
    offset_b = (1365 * cur_val) / 128;
    G8_GX_MTX_TRANS = offset_a + G8_AS_U32(-2 * offset_b) +
                      G8_AS_U32(-2 * ((1365 * (128 - quad->gauge_max)) / 128));
    G8_GX_MTX_TRANS = 0;
    G8_GX_MTX_TRANS = 0;
    G8_GX_MTX_MODE = 3;
    G8_GX_MTX_IDENTITY = 0;
    G8_GX_MTX_MODE = 2;
    G8_GX_DIF_AMB = 32768;
    G8_GX_SPE_EMI = 0;
    G8_GX_POLYGON_ATTR = (G8_AS_U16(quad->poly_alpha_bits) & 0x1fffffffu) | 0x69c00000u;
    G8GX_BindBillboardTex(1, 0, 1, g_G8BillboardTexParams[1], 31, 0);
    G8_GX_BEGIN = 3;
    G8_GX_TEXCOORD = 0x00480000u;
    G8_GX_VTX_16 = 0x021efa40u;
    G8_GX_VTX_16 = 16;
    G8_GX_TEXCOORD = 0x00480800u;
    G8_GX_VTX_16 = 0x021e05c0u;
    G8_GX_VTX_16 = 16;
    G8_GX_TEXCOORD = 0x03440000u;
    G8_GX_VTX_16 = 0xfdcefa40u;
    G8_GX_VTX_16 = 16;
    G8_GX_TEXCOORD = 0x03440800u;
    G8_GX_VTX_16 = 0xfdce05c0u;
    G8_GX_VTX_16 = 16;
    G8_GX_END = 0;
    G8_GX_MTX_POP = 1;
    if (quad->sub_flag_a && !quad->sub_flag_b)
        G8Billboard_DrawOverlay(quad);
}
