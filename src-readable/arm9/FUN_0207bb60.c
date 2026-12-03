// FUN_0207bb60 - readable. matched: src/arm9/FUN_0207bb60.c
//
// Renders one billboarded Zonde lightning bolt lane as a jagged quad strip
// directly to the DS 3D geometry FIFO, tracking any locked target offset.

#include "psz_arm9_final_c.h"

void ZondeEffect_DrawBolt(FcZondeEffect *fx, int taper, int lane)
{
    VecFx32 offset, target, diff;
    MtxFx33 cam_mtx;
    s16 trig1_s, trig1_c, trig2_s, trig2_c;
    int seg_k, width, tex_v, pos_z, neg_k, amount, pos_x, flip, count, idx;

    if (FC_GfxCtxFlag)
        FC_GfxSetActiveCtx(FC_GfxCtxFlag, 1);

    offset.x = 0;
    offset.y = 0;
    offset.z = 0;

    if (fx->target_handle != -1 && FC_TargetGetWorldPos(&target, fx->target_handle, fx->target_sub)) {
        FC_Vec3Sub(&diff, &target, &fx->pos);
        trig1_s = 0;
        trig1_c = 0;
        FC_CamGetSinCosYaw(FC_CamGetActiveId(), &trig1_s, &trig1_c);
        FC_Mat33RotY(&cam_mtx, trig1_s, trig1_c);
        MTX_Inverse33(&cam_mtx, &cam_mtx);
        FC_Vec3AddMat33(&offset, &offset, &cam_mtx, &diff);
    }

    FC_GxLoadCamMtx();
    FC_REG_GX_MTX_PUSH = 0;
    fc_gx_translate(fx->pos.x, fx->pos.y, fx->pos.z);
    trig2_s = 0;
    trig2_c = 0;
    FC_CamGetSinCosYaw(FC_CamGetActiveId(), &trig2_s, &trig2_c);
    FC_GxMultRotY(trig2_s, trig2_c);
    FC_REG_GX_MTX_MODE = 3;
    FC_REG_GX_MTX_IDENTITY = 0;
    FC_REG_GX_MTX_MODE = 2;

    FC_GxSetMatColorA(0x7fff, 0x7fff, 1);
    FC_GxSetMatColorB(0x7fff, 0, 0);
    FC_GxSetTexImageParam(6, 1, 2, 0, 0, 0, 0, FC_AS_U16(fx->tex_slot_a) << 3);
    FC_REG_GX_PLTT_BASE = FC_AS_UINT(FC_AS_U16(fx->tex_slot_b)) >> 1;
    FC_GxSetPolygonAttr(1, 0, 1, lane + 10, 24, 0x8000);
    FC_GxSetTexMode(1);

    flip = FC_AS_INT(FC_RngNextMod(FC_RngStateDat, 2));
    FC_REG_GX_BEGIN = 3;

    count = fx->lane_steps[lane];
    if (count > fx->seg_count + 2)
        count = fx->seg_count + 2;
    else
        fx->lane_steps[lane] = count + 1;

    width = fx->bolt_width;
    if (lane == 0 && fx->tier_index >= 0 && fx->tier_index < 3)
        width = FC_AS_S16((FC_ZondeWidthTable[fx->tier_index] << 12) / 10);

    for (idx = 0; idx < count; idx++) {
        s16 jitter = FC_AS_S16(FC_RngNextMod(FC_RngStateDat, 0x800));

        if (flip)
            jitter *= -1;
        seg_k = idx;
        if (idx == count - 1)
            seg_k = idx - 1;
        amount = FC_AS_S16(((fx->seg_count + 2) - idx) * taper / (fx->seg_count + 2));
        pos_x = FC_AS_S16((offset.x / count) * idx);
        pos_z = FC_AS_S16((offset.z / count) * idx);
        tex_v = seg_k << 17;
        FC_GxTexCoord(0, tex_v);
        neg_k = -seg_k;
        FC_GxVtx16(FC_AS_S16(pos_x + (amount + (jitter - width))),
                   FC_AS_S16(fx->seg_height * neg_k), FC_AS_S16(pos_z));
        FC_GxTexCoord(0x20000, tex_v);
        FC_GxVtx16(FC_AS_S16(pos_x + (amount + (jitter + width))),
                   FC_AS_S16(fx->seg_height * neg_k), FC_AS_S16(pos_z));
        if (flip == 0)
            flip = 1;
        else
            flip = 0;
    }

    FC_REG_GX_END = 0;
    FC_REG_GX_MTX_POP = 1;
}
