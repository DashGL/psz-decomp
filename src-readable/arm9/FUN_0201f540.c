// FUN_0201f540 - readable. matched: src/arm9/FUN_0201f540.c
/* Evaluate a texture SRT animation entry (translation, rotation, scale) at a given frame into out. */
#include "psz_arm_tail_v1.h"

void NNSi_G3dCalcTexSrtResult(const At1G3dResAnmHdr *anm, u32 index, u32 frame, At1G3dTexSrtResult *out)
{
    const At1G3dTexSrtData *srt_data = At1_G3dGetTexSrtData(&anm->dict, index);
    u32 flags = out->flag;
    u32 val_s, val_t, rot_packed;

    val_s = NNSi_G3dCalcTexSrtLinear(anm, srt_data->trans_s, srt_data->trans_s_ex, frame);
    val_t = NNSi_G3dCalcTexSrtLinear(anm, srt_data->trans_t, srt_data->trans_t_ex, frame);
    if (!val_s && !val_t)
        flags |= 4;
    else {
        out->trans_s = val_s;
        out->trans_t = val_t;
        flags &= ~4u;
    }

    rot_packed = NNSi_G3dCalcTexSrtRot(anm, srt_data->rot, srt_data->rot_ex, frame);
    if (rot_packed == 0x10000000u)
        flags |= 2;
    else {
        out->cos_r = AT1_U16(rot_packed);
        out->sin_r = AT1_U16(rot_packed >> 16);
        flags &= ~2u;
    }

    val_s = NNSi_G3dCalcTexSrtLinear(anm, srt_data->scale_s, srt_data->scale_s_ex, frame);
    val_t = NNSi_G3dCalcTexSrtLinear(anm, srt_data->scale_t, srt_data->scale_t_ex, frame);
    if (val_s == 0x1000 && val_t == 0x1000)
        flags |= 1;
    else {
        out->scale_s = val_s;
        out->scale_t = val_t;
        flags &= ~1u;
    }

    out->flag = flags;
}
