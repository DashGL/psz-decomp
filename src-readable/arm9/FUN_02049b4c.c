// FUN_02049b4c - readable. matched: src/arm9/FUN_02049b4c.c
/* Render a laser beam quad through the DS 3D geometry FIFO and recompute its world-space hitbox center/yaw. */
#include "psz_arm9_final_b.h"

void EffectLaser_Draw(char *laser)
{
    FbTransform43 mtx_a;
    FbMat33U32 rot_a;
    FbVec3U32 pos_a;
    FbTransform43 rot_mtx, base_mtx, point_mtx, mtx_b;
    FbMat33U32 rot_b;
    FbVec3U32 offset_v, out_v;
    int reach_origin, scale_val, beam_len, beam_width, fade_start;
    char *owner, *model;

    if (g_FbPlayerMgrPtr)
        FbSceneMgr_SetDrawPass(g_FbPlayerMgrPtr, 1);
    FbG3_ResetState();
    FB_G3_REG(0x04000444) = 0;

    if (FB_S32_AT(laser, 152) != -1) {
        owner = FbEntity_LookupById(FB_LP_U32(laser, 232));
        if (owner) {
            model = FB_LP_PTR(owner, 140);
            if (model) {
                FbMtx43_Identity(&mtx_a);
                FbMtx33_Identity(&rot_a);
                FbModel_GetNodeTransform(model, FB_LP_U32(laser, 152), &mtx_a, &rot_a);
                FbFx_ComputeAttachedPos(&pos_a, &mtx_a, &rot_a, FB_ADD_BYTES(laser, 92));
                fb_g3_translate(pos_a.x, pos_a.y, pos_a.z);
                FB_G3_REG(0x04000468) = rot_a.w[0];
                FB_G3_REG(0x04000468) = rot_a.w[1];
                FB_G3_REG(0x04000468) = rot_a.w[2];
                FB_G3_REG(0x04000468) = rot_a.w[3];
                FB_G3_REG(0x04000468) = rot_a.w[4];
                FB_G3_REG(0x04000468) = rot_a.w[5];
                FB_G3_REG(0x04000468) = rot_a.w[6];
                FB_G3_REG(0x04000468) = rot_a.w[7];
                FB_G3_REG(0x04000468) = rot_a.w[8];
            }
        }
    } else
        fb_g3_translate(FB_LP_U32(laser, 92), FB_LP_U32(laser, 96), FB_LP_U32(laser, 100));

    {
        u32 sc = FB_U32(FB_INT(FB_S16_AT(laser, 278))) << 12;

        fb_g3_scale(sc, sc, sc);
    }
    FB_G3_REG(0x04000440) = 3;
    FB_G3_REG(0x04000454) = 0;
    FB_G3_REG(0x04000440) = 2;
    fb_g3_mat_diff_amb(FB_LP_U16(laser, 300), FB_LP_U16(laser, 300));
    FB_G3_REG(0x040004c4) = FB_LP_U16(laser, 300);
    fb_g3_tex_image_param(FB_U16(FB_LP_U32(laser, 264)));
    FB_G3_REG(0x040004ac) = FB_U32(FB_U16(FB_LP_U32(laser, 268))) >> 1;
    FB_G3_REG(0x040004a4) = 0x0a1f80c1u;
    FB_G3_DISP3DCNT = (FB_G3_DISP3DCNT & ~0x3000) | 8;
    FB_G3_REG(0x04000500) = 3;

    scale_val = FB_S16_AT(laser, 278);
    beam_width = FB_S16(4096 / (scale_val << 4));
    fade_start = 0;
    reach_origin = FB_S16(FB_LP_U32(laser, 288));
    beam_len = FB_S16((reach_origin * FB_S32_AT(laser, 292)) / 15);
    if (FB_S32_AT(laser, 148) > ((FB_S32_AT(laser, 296) + 15) << 12))
        fade_start = FB_S16(((15 - (FB_S32_AT(laser, 72) - FB_S32_AT(laser, 148)) / 4096) * reach_origin) / 15);
    FB_LP_U32(laser, 280) = FB_U32(beam_width * scale_val);
    FB_LP_U32(laser, 284) = FB_U32((beam_len - fade_start) * FB_S16_AT(laser, 278));

    FbMtx43_Identity(&rot_mtx);
    FbMtx43_RotY(&rot_mtx, FB_S16_AT(laser, 274), FB_S16_AT(laser, 276));
    FbMtx43_Identity(&base_mtx);
    FbMtx43_Concat(&base_mtx, &rot_mtx, &base_mtx);
    if (FB_S32_AT(laser, 152) != -1)
        FbMtx43_Identity(&base_mtx);

    FB_G3_REG(0x04000488) = 0;
    FbMtx43_Trans(&base_mtx, &point_mtx, -beam_width, 0, fade_start);
    fb_g3_vtx(FB_S16(point_mtx.w[9]), FB_S16(point_mtx.w[10]), FB_S16(point_mtx.w[11]));
    FB_LP_U32(laser, 304) = point_mtx.w[9];
    FB_LP_U32(laser, 308) = point_mtx.w[11];

    FB_G3_REG(0x04000488) = 0x01000000u;
    FbMtx43_Trans(&base_mtx, &point_mtx, beam_width, 0, fade_start);
    fb_g3_vtx(FB_S16(point_mtx.w[9]), FB_S16(point_mtx.w[10]), FB_S16(point_mtx.w[11]));

    FB_G3_REG(0x04000488) = 0x00000100u;
    FbMtx43_Trans(&base_mtx, &point_mtx, -beam_width, 0, beam_len);
    fb_g3_vtx(FB_S16(point_mtx.w[9]), FB_S16(point_mtx.w[10]), FB_S16(point_mtx.w[11]));

    FB_G3_REG(0x04000488) = 0x01000100u;
    FbMtx43_Trans(&base_mtx, &point_mtx, beam_width, 0, beam_len);
    fb_g3_vtx(FB_S16(point_mtx.w[9]), FB_S16(point_mtx.w[10]), FB_S16(point_mtx.w[11]));

    FB_S32_AT(laser, 304) = (FB_S32_AT(laser, 304) + (FB_S32(point_mtx.w[9]) - FB_S32_AT(laser, 304)) / 2) * FB_S16_AT(laser, 278);
    FB_S32_AT(laser, 308) = (FB_S32_AT(laser, 308) + (FB_S32(point_mtx.w[11]) - FB_S32_AT(laser, 308)) / 2) * FB_S16_AT(laser, 278);

    if (FB_S32_AT(laser, 152) != -1) {
        owner = FbEntity_LookupById(FB_LP_U32(laser, 232));
        if (owner) {
            model = FB_LP_PTR(owner, 140);
            if (model) {
                FbMtx43_Identity(&mtx_b);
                FbMtx33_Identity(&rot_b);
                FbModel_GetNodeTransform(model, FB_LP_U32(laser, 152), &mtx_b, &rot_b);
                {
                    u32 reach = FB_LP_U32(laser, 288);

                    offset_v.x = 0;
                    offset_v.y = 0;
                    offset_v.z = reach;
                }
                FbFx_ComputeAttachedPos(&out_v, &mtx_b, &rot_b, &offset_v);
                FB_LP_U32(laser, 304) = out_v.x - FB_LP_U32(laser, 92);
                FB_LP_U32(laser, 308) = out_v.z - FB_LP_U32(laser, 100);
                FB_LP_U16(laser, 272) = FB_U16(FbMath_Atan2Idx(out_v.x - mtx_b.w[9], out_v.z - mtx_b.w[11]));
                FB_LP_U32(laser, 284) = FB_LP_U32(laser, 288) + (FB_U32(FB_INT(FB_S16_AT(laser, 278))) << 12);
            }
        }
    }

    FB_G3_REG(0x04000504) = 0;
    FB_G3_REG(0x04000448) = 1;
}
