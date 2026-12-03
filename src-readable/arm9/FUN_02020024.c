// FUN_02020024 - readable. matched: src/arm9/FUN_02020024.c
/* Build a texture SRT 4x4 matrix command packet via mode dispatch, scale S/T, and submit to GE. */
#include "psz_nns_arm_v4.h"

void NNSi_G3dSendTexSRT(NnsG3dMatData4 *material)
{
    NnsG3dTexSrtPacket4 tex_pkt;

    if (material->flags & NNS_G3D_TEX_SRT_FLAG_LOAD)
        tex_pkt.cmd = NNS_G3D_CMD_TEX_MTX_LOAD44;
    else
        tex_pkt.cmd = NNS_G3D_CMD_TEX_MTX_MULT44;
    tex_pkt.mtx_mode_tex = NNS_G3D_MTX_MODE_TEXTURE;
    tex_pkt.mtx_mode_pos = NNS_G3D_MTX_MODE_POS_VEC;
    tex_pkt.mtx[2] = tex_pkt.mtx[3] = tex_pkt.mtx[6] = tex_pkt.mtx[7] = tex_pkt.mtx[8] =
        tex_pkt.mtx[9] = tex_pkt.mtx[10] = tex_pkt.mtx[11] = tex_pkt.mtx[14] = 0;
    tex_pkt.mtx[15] = NNS_G3D_FX32_ONE;
    g_NnsG3dTexSrtModeTable[material->flags & NNS_G3D_TEX_SRT_MODE_MASK](tex_pkt.mtx, material);
    if (material->scale_s != NNS_G3D_FX32_ONE) {
        tex_pkt.mtx[0] = NNS4_FX_MUL(material->scale_s, tex_pkt.mtx[0]);
        tex_pkt.mtx[1] = NNS4_FX_MUL(material->scale_s, tex_pkt.mtx[1]);
        tex_pkt.mtx[12] = NNS4_FX_MUL(material->scale_s, tex_pkt.mtx[12]);
    }
    if (material->scale_t != NNS_G3D_FX32_ONE) {
        tex_pkt.mtx[4] = NNS4_FX_MUL(material->scale_t, tex_pkt.mtx[4]);
        tex_pkt.mtx[5] = NNS4_FX_MUL(material->scale_t, tex_pkt.mtx[5]);
        tex_pkt.mtx[13] = NNS4_FX_MUL(material->scale_t, tex_pkt.mtx[13]);
    }
    NNS_G3dGeBufferOP_N4(tex_pkt.cmd, NNS4_PKT_DATA_PTR(tex_pkt), NNS_G3D_TEX_SRT_PKT_WORDS);
}
