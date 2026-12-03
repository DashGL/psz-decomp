// FUN_0201c250 - readable. matched: src/arm9/FUN_0201c250.c
/* Execute the NNS_G3d SBC PRJMAP command: configure position-source projective texture matrix on the GE. */
#define FA_SELF_0201C250
#include "psz_arm9_final_a.h"

void FaG3d_SbcCmdPrjMap(FaG3dRS *rs)
{
    u32 glb_flags, tex_w, tex_h;
    int stage, skip;
    int saved_mtx[12], clip_mtx[16];
    int param_store; u32 packed_st;
    int param_mode, param_restore;

    if (!(rs->flag & 0x200) && (rs->flag & 1)) {
        FaG3dMatAnmResult *mat_res;
        FaG3d_GeGetMtx(saved_mtx, 0);
        param_store = 30;
        FaG3d_GeBufferOpN(19, &param_store, 1);

        mat_res = rs->mat_anm_result;
        if ((mat_res->prm_tex_image & 0xc0000000u) != 0xc0000000u) {
            mat_res->prm_tex_image &= ~0xc0000000u;
            rs->mat_anm_result->prm_tex_image |= 0xc0000000u;
            g_FaEnvMapCmdHdr[1] = rs->mat_anm_result->prm_tex_image;
            FaG3d_GeBufferOpN(g_FaEnvMapCmdHdr[0], g_FaPrjMapCmdParam, 1);
        }

        stage = rs->cb_prjmap ? rs->cb_prjmap_timing : 0;
        if (stage == 1) {
            rs->flag &= ~0x40;
            rs->cb_prjmap(rs);
            stage = rs->cb_prjmap ? rs->cb_prjmap_timing : 0;
            skip = rs->flag & 0x40;
        } else
            skip = 0;
        if (!skip) {
            mat_res = rs->mat_anm_result;
            tex_h = mat_res->orig_height;
            tex_w = mat_res->orig_width;
            g_FaPrjMapTexMtx[0] = tex_w << 15;
            g_FaPrjMapTexMtx[5] = (0 - tex_h) << 15;
            g_FaPrjMapTexMtx[12] = tex_w << 15;
            g_FaPrjMapTexMtx[13] = tex_h << 15;
            FaG3d_GeBufferOpN(22, g_FaPrjMapTexMtx, 16);
        }

        if (stage == 2) {
            rs->flag &= ~0x40;
            rs->cb_prjmap(rs);
            stage = rs->cb_prjmap ? rs->cb_prjmap_timing : 0;
            skip = rs->flag & 0x40;
        } else
            skip = 0;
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
                FaG3d_GeBufferOpN(24, effect_mtx, 16);
            }
        }

        if (stage == 3) {
            rs->flag &= ~0x40;
            rs->cb_prjmap(rs);
            skip = rs->flag & 0x40;
        } else
            skip = 0;
        if (!skip) {
            glb_flags = g_FaG3dGlbU32[0x3f];
            if (glb_flags & 1) {
                FaG3d_GeBufferOpN(28, g_FaG3dGlbCamPosU32, 3);
                FaG3d_GeBufferOpN(26, g_FaG3dGlbEffectMtxU32, 9);
                FaG3d_GeBufferOpN(25, saved_mtx, 12);
            } else if (glb_flags & 2)
                FaG3d_GeBufferOpN(25, saved_mtx, 12);
            else {
                FaG3d_GeBufferOpN(25, FaG3d_GetInvCamMtx(), 12);
                FaG3d_GeBufferOpN(25, saved_mtx, 12);
            }
            FaG3d_GeFlushBuffer();
            FA_REG_MTX_MODE = 0;
            FA_REG_MTX_PUSH = 0;
            FA_REG_MTX_IDENTITY = 0;
            while (FaG3x_GetClipMtx(clip_mtx)) {}
            FA_REG_MTX_POP = 1;
            FA_REG_MTX_MODE = 3;
            FaG3d_GeBufferOpN(22, clip_mtx, 16);
            packed_st = FaG3d_PackTexCoord(clip_mtx[12] >> 4, clip_mtx[13] >> 4);
            FaG3d_GeBufferOpN(34, &packed_st, 1);
        }

        param_mode = 2;
        FaG3d_GeBufferOpN(16, &param_mode, 1);
        param_restore = 30;
        FaG3d_GeBufferOpN(20, &param_restore, 1);
    }

    rs->cmd += 3;
}
