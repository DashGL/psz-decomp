// FUN_0200e31c - readable. matched: src/arm9/FUN_0200e31c.c
/* Update a sound stream's base volume and reapply hardware volume on each assigned channel. */
#include <psz_sdk_arm.h>

void NNS_SndStrmSetVolume(NnsSndStrm *strm, s32 volume)
{
    u32 ch_no;
    s32 ch_idx;

    strm->volume = volume;
    for (ch_idx = 0; ch_idx < strm->num_channels; ch_idx++) {
        u32 hw_vol;
        ch_no = strm->channels[ch_idx];
        hw_vol = SND_CalcChannelVolume(strm->volume + g_NnsSndStrmChTable[ch_no].volume);
        SND_SetChannelVolume(SDK_ARM_BIT_MASK(ch_no), hw_vol & NNS_SND_STRM_VOL_MASK,
            SDK_ARM_S32(hw_vol) >> NNS_SND_STRM_VOL_SHIFT);
    }
}
