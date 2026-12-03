// FUN_0207c4c0 - readable. matched: src/arm9/FUN_0207c4c0.c
//
// Renders a Gizonde chain-lightning bolt as a randomized horizontal quad strip
// along the bolt yaw directly through the DS 3D geometry FIFO.

#include "psz_arm9_final_c.h"

void GizondeEffect_DrawBolt(FcGizondeEffect *fx)
{
    s16 cam_sin, cam_cos, jitter_x, jitter_y;
    int seg_k;
    s16 left_x, seg_z, right_x;
    int tex_v, flip_x, flip_y, count, idx;

    if (FC_GfxCtxFlag)
        FC_GfxSetActiveCtx(FC_GfxCtxFlag, 1);
    FC_GxLoadCamMtx();
    FC_REG_GX_MTX_PUSH = 0;
    fc_gx_translate(fx->origin.x, fx->origin.y, fx->origin.z);
    cam_sin = 0;
    cam_cos = 0;
    FC_CamGetSinCosPitch(FC_CamGetActiveId(), &cam_sin, &cam_cos);
    {
        int tbl_idx = fx->bolt_yaw;
        tbl_idx >>= 4;
        FC_GxMultRotY(FC_SinCosTableDat[tbl_idx * 2], FC_SinCosTableDat[tbl_idx * 2 + 1]);
    }
    fc_gx_scale(fx->scale_x << 12, 4096, fx->scale_z << 12);
    FC_REG_GX_MTX_MODE = 3;
    FC_REG_GX_MTX_IDENTITY = 0;
    FC_REG_GX_MTX_MODE = 2;
    FC_GxSetMatColorA(0x7fff, 0x7fff, 1);
    FC_GxSetMatColorB(0x7fff, 0, 0);
    FC_GxSetTexImageParam(6, 1, 2, 0, 0, 0, 0, FC_AS_U16(fx->tex_slot_a) << 3);
    FC_REG_GX_PLTT_BASE = FC_AS_UINT(FC_AS_U16(fx->tex_slot_b)) >> 1;
    FC_GxSetPolygonAttr(1, 0, 3, 10, 24, 0x8000);
    FC_GxSetTexMode(1);

    flip_x = FC_RngNextMod(FC_RngStateDat, 2);
    flip_y = FC_RngNextMod(FC_RngStateDat, 2);
    FC_REG_GX_BEGIN = 3;

    count = fx->draw_steps;
    if (count > fx->seg_count + 2)
        count = fx->seg_count + 2;
    else
        fx->draw_steps = count + 1;

    for (idx = 0; idx < count; idx++) {
        jitter_x = FC_AS_S16(FC_RngNextMod(FC_RngStateDat, 1024));
        jitter_y = FC_AS_S16(FC_RngNextMod(FC_RngStateDat, 1024));
        if (flip_x)
            jitter_x *= -1;
        if (flip_y)
            jitter_y *= -1;
        seg_k = idx;
        if (idx == count - 1)
            seg_k = idx - 1;
        left_x = jitter_x - fx->bolt_width;
        seg_z = fx->seg_step * seg_k;
        tex_v = seg_k << 17;
        FC_GxTexCoord(0, tex_v);
        FC_GxVtx16(left_x, jitter_y, seg_z);

        right_x = jitter_x + fx->bolt_width;
        seg_z = fx->seg_step * seg_k;
        FC_GxTexCoord(0x20000, tex_v);
        FC_GxVtx16(right_x, jitter_y, seg_z);

        if (flip_x == 0)
            flip_x = 1;
        else
            flip_x = 0;
        if (flip_y == 0)
            flip_y = 1;
        else
            flip_y = 0;
    }

    FC_REG_GX_END = 0;
    FC_REG_GX_MTX_POP = 1;
}
