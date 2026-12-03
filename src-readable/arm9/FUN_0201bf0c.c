// FUN_0201bf0c - readable. matched: src/arm9/FUN_0201bf0c.c
/* Execute the NNS_G3d SBC ENVMAP command: configure normal-source texture generation and upload effect matrix. */
#define FA_SELF_0201BF0C
#include "psz_arm9_final_a.h"

void FaG3d_SbcCmdEnvMap(FaG3dRS *rs)
{
    if (!(rs->flag & 0x200) && (rs->flag & 1)) {
        FaG3dMatAnmResult *mat_res = rs->mat_anm_result;
        int stage, skip;

        if ((mat_res->prm_tex_image & 0xc0000000u) != 0x80000000u) {
            mat_res->prm_tex_image &= ~0xc0000000u;
            rs->mat_anm_result->prm_tex_image |= 0x80000000u;
            g_FaEnvMapCmdHdr[3] = rs->mat_anm_result->prm_tex_image;
            FaG3d_GeBufferOpN(g_FaEnvMapCmdHdr[2], g_FaEnvMapCmdParam, 1);
        }

        FaG3d_GeMtxMode(3);

        stage = rs->cb_envmap ? rs->cb_envmap_timing : 0;
        skip = FaG3d_RunEnvCbStage(rs, &stage, 1);
        if (!skip) {
            FaG3dMatAnmResult *active = rs->mat_anm_result;
            s32 tex_w = active->orig_width;
            s32 tex_h = active->orig_height;
            FaG3d_GeScale(tex_w << 15, -tex_h << 15, 0x10000);
            FaG3d_GeTexCoord(tex_w << 11, tex_h << 11);
        }

        skip = FaG3d_RunEnvCbStage(rs, &stage, 2);
        if (!skip) {
            u32 mat_idx = rs->cmd[1];
            FaG3dResMatData *mat_data = FaG3d_GetMatDataByIdx(rs->res_mat, mat_idx);
            u16 mat_flag = mat_data->flag;
            if (mat_flag & 0x2000) {
                const u8 *effect_mtx = FA_CU8_PTR(mat_data) + sizeof(FaG3dResMatData);
                if (!(mat_flag & 2))
                    effect_mtx += 8;
                if (!(mat_flag & 4))
                    effect_mtx += 4;
                if (!(mat_flag & 8))
                    effect_mtx += 8;
                FaG3d_GeBufferOpN(0x18, effect_mtx, 16);
            }
        }

        skip = FaG3d_RunEnvCbStage(rs, &stage, 3);
        if (!skip) {
            s32 vec_mtx[9];
            u32 glb_flags;
            FaG3d_GeMtxMode(2);
            FaG3d_GeGetMtx(0, vec_mtx);
            FaG3d_GeMtxMode(3);
            glb_flags = g_FaG3dGlbU32[0x3f];
            if (glb_flags & 1) {
                FaG3d_GeBufferOpN(0x1a, g_FaG3dGlbCamMtxU32, 9);
                FaG3d_GeBufferOpN(0x1a, g_FaG3dGlbEffectMtxU32, 9);
                FaG3d_GeBufferOpN(0x1a, vec_mtx, 9);
            } else if (glb_flags & 2) {
                FaG3d_GeBufferOpN(0x1a, g_FaG3dGlbCamMtxU32, 9);
                FaG3d_GeBufferOpN(0x1a, vec_mtx, 9);
            } else
                FaG3d_GeBufferOpN(0x1a, vec_mtx, 9);
        }

        FaG3d_GeMtxMode(2);
    }
    rs->cmd += 3;
}
