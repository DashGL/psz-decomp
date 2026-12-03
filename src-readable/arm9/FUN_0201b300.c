// FUN_0201b300 - readable. matched: src/arm9/FUN_0201b300.c
/* Execute the NNS_G3d SBC BBY (Y-axis cylindrical billboard) command, aligning the matrix around Y. */
#define FA_SELF_0201B300
#include "psz_arm9_final_a.h"

void FaG3d_SbcCmdBillboardY(FaG3dRS *rs, int mode)
{
    int cmd_size = 2, stage, skip;
    int clip_mtx[16], inv_srt[16], inv_cam[16];
    int *trans_slot = g_FaBbyCmdTrans;
    int *scale_slot = g_FaBbyCmdScale;
    int *rot_slot = g_FaBbyCmdRot;
    u32 glb_flags;

    if (rs->flag & 0x200) {
        if (mode == 0x40 || mode == 0x60)
            ++cmd_size;
        if (mode == 0x20 || mode == 0x60)
            ++cmd_size;
        rs->cmd += cmd_size;
        return;
    }

    if (mode == 0x40 || mode == 0x60) {
        ++cmd_size;
        if (!(rs->flag & 0x100)) {
            int mtx_idx;
            if (mode == 0x40)
                mtx_idx = rs->cmd[2];
            else
                mtx_idx = rs->cmd[3];
            FaG3d_GeBufferOpN(0x14, &mtx_idx, 1);
        }
    }

    stage = rs->cb_bby ? rs->cb_bby_timing : 0;
    if (stage == 1) {
        rs->flag &= ~0x40;
        rs->cb_bby(rs);
        stage = rs->cb_bby ? rs->cb_bby_timing : 0;
        skip = rs->flag & 0x40;
    } else
        skip = 0;

    if (!(rs->flag & 0x100) && !skip) {
        FaG3d_GeFlushBuffer();
        FA_REG_GXFIFO = 0x151110;
        FA_REG_GXFIFO = 0;
        FA_REG_GXFIFO = 0;
        while (FaG3x_GetClipMtx(clip_mtx)) {}
        glb_flags = g_FaG3dGlbWords[0x3f];
        if (glb_flags & 1) {
            FaMtx_Copy43To44(FaG3d_GetInvSrtMtx(), inv_srt);
            MTX_Concat44(FA_CMTX44_PTR(clip_mtx), FA_CMTX44_PTR(inv_srt), FA_MTX44_PTR(clip_mtx));
        } else if (glb_flags & 2) {
            FaMtx_Copy43To44(g_FaG3dGlbCamMtx, inv_cam);
            MTX_Concat44(FA_CMTX44_PTR(clip_mtx), FA_CMTX44_PTR(inv_cam), FA_MTX44_PTR(clip_mtx));
        }
        trans_slot[0] = clip_mtx[12];
        trans_slot[1] = clip_mtx[13];
        trans_slot[2] = clip_mtx[14];
        scale_slot[0] = VEC_Mag(FA_CVEC3_PTR(clip_mtx));
        scale_slot[1] = VEC_Mag(FA_CVEC3_PTR(clip_mtx + 4));
        scale_slot[2] = VEC_Mag(FA_CVEC3_PTR(clip_mtx + 8));
        if (clip_mtx[5] || clip_mtx[6]) {
            VEC_Normalize(FA_CVEC3_PTR(clip_mtx + 4), FA_VEC3_PTR(rot_slot + 3));
            rot_slot[7] = -rot_slot[5];
            rot_slot[8] = rot_slot[4];
        } else {
            VEC_Normalize(FA_CVEC3_PTR(clip_mtx + 8), FA_VEC3_PTR(rot_slot + 6));
            rot_slot[5] = -rot_slot[7];
            rot_slot[4] = rot_slot[8];
        }
        glb_flags = g_FaG3dGlbWords[0x3f];
        if (glb_flags & 1) {
            FA_REG_GXFIFO = 0x171012;
            MI_CpuSend32(g_FaBbyCmdHdr, FA_REG_GXFIFO_PTR, 8);
            MI_CpuSend32(FaG3d_GetSrtMtx(), FA_REG_GXFIFO_PTR, 48);
            FA_REG_GXFIFO = 0x1b19;
            MI_CpuSend32(g_FaBbyCmdRot, FA_REG_GXFIFO_PTR, 60);
        } else if (glb_flags & 2) {
            FA_REG_GXFIFO = 0x171012;
            MI_CpuSend32(g_FaBbyCmdHdr, FA_REG_GXFIFO_PTR, 8);
            MI_CpuSend32(FaG3d_GetInvCamMtx(), FA_REG_GXFIFO_PTR, 48);
            FA_REG_GXFIFO = 0x1b19;
            MI_CpuSend32(g_FaBbyCmdRot, FA_REG_GXFIFO_PTR, 60);
        } else
            MI_CpuSend32(g_FaBbyCmdFull, FA_REG_GXFIFO_PTR, 72);
    }

    if (stage == 3) {
        rs->flag &= ~0x40;
        rs->cb_bby(rs);
        skip = rs->flag & 0x40;
    } else
        skip = 0;

    if (mode == 0x20 || mode == 0x60) {
        ++cmd_size;
        if (!skip && !(rs->flag & 0x100)) {
            int mtx_idx = rs->cmd[2];
            FaG3d_GeBufferOpN(0x13, &mtx_idx, 1);
        }
    }
    rs->cmd += cmd_size;
}
