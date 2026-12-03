// FUN_0201dc70 - readable. matched: src/arm9/FUN_0201dc70.c
/* Evaluate translation, rotation, and scale tracks for a joint node at a fixed-point animation frame. */
#define FA_SELF_0201DC70
#include "psz_arm9_final_a.h"

void FaG3d_CalcJntAnm(FaG3dResJntAnm *res_anm, u32 node_idx, int frame, FaG3dJntAnmOut *out_jnt)
{
    u32 *track = FA_RES_JNT_TAG_PTR(res_anm, node_idx);
    u32 tag_flags = *track;
    int interpolate;
    s32 scale_vals[6];

    if (tag_flags & 1)
        out_jnt->flag = 7;
    else {
        track++;
        interpolate = FA_BOOL((frame & 0xfff) && (res_anm->flag & 1));
        out_jnt->flag = 0;

        if (!(tag_flags & 6)) {
            if (!(tag_flags & 8)) {
                FaG3d_LoadTransTrack(&out_jnt->tx, frame, track, res_anm, interpolate);
                track += 2;
            } else
                out_jnt->tx = FA_S32(*track++);
            if (!(tag_flags & 16)) {
                FaG3d_LoadTransTrack(&out_jnt->ty, frame, track, res_anm, interpolate);
                track += 2;
            } else
                out_jnt->ty = FA_S32(*track++);
            if (!(tag_flags & 32)) {
                FaG3d_LoadTransTrack(&out_jnt->tz, frame, track, res_anm, interpolate);
                track += 2;
            } else
                out_jnt->tz = FA_S32(*track++);
        } else if (tag_flags & 2)
            out_jnt->flag |= 4;
        else
            FaG3d_SetDefaultTrans(out_jnt);

        if (!(tag_flags & 0xc0)) {
            if (!(tag_flags & 0x100)) {
                if (interpolate)
                    FaG3d_GetRotDataInterp(&out_jnt->m00, frame, track, res_anm);
                else
                    FaG3d_GetRotData(&out_jnt->m00, frame, track, res_anm);
                track += 2;
            } else {
                if (FaG3d_DecodePackedRot(&out_jnt->m00, FA_RES_JNT_ROT3_PTR(res_anm), FA_RES_JNT_ROT5_PTR(res_anm), *track)) {
                    s32 cx = (out_jnt->m01 * out_jnt->m12 - out_jnt->m02 * out_jnt->m11) >> 12;
                    s32 cy = (out_jnt->m02 * out_jnt->m10 - out_jnt->m00 * out_jnt->m12) >> 12;
                    s32 cz = (out_jnt->m00 * out_jnt->m11 - out_jnt->m01 * out_jnt->m10) >> 12;
                    out_jnt->m20 = cx;
                    out_jnt->m21 = cy;
                    out_jnt->m22 = cz;
                }
                track++;
            }
        } else if (tag_flags & 0x40)
            out_jnt->flag |= 2;
        else
            FaG3d_SetDefaultRot(out_jnt);

        if (!(tag_flags & 0x600)) {
            if (!(tag_flags & 0x800))
                FaG3d_LoadScaleTrack(&scale_vals[0], &scale_vals[3], frame, track, res_anm, interpolate);
            else {
                scale_vals[0] = FA_S32(track[0]);
                scale_vals[3] = FA_S32(track[1]);
            }
            if (!(tag_flags & 0x1000))
                FaG3d_LoadScaleTrack(&scale_vals[1], &scale_vals[4], frame, track + 2, res_anm, interpolate);
            else {
                scale_vals[1] = FA_S32(track[2]);
                scale_vals[4] = FA_S32(track[3]);
            }
            if (!(tag_flags & 0x2000))
                FaG3d_LoadScaleTrack(&scale_vals[2], &scale_vals[5], frame, track + 4, res_anm, interpolate);
            else {
                scale_vals[2] = FA_S32(track[4]);
                scale_vals[5] = FA_S32(track[5]);
            }
        } else if (tag_flags & 0x200)
            out_jnt->flag |= 1;
        else {
            FaG3d_SetDefaultScale(out_jnt);
            return;
        }
    }

    (*g_FaG3dActiveRS->func_jnt_scale)(out_jnt, scale_vals, g_FaG3dActiveRS->cmd, (out_jnt->flag & 1) ? 4 : 0);
}
