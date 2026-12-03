// FUN_020697a4 - readable. matched: src/arm9/FUN_020697a4.c
/* Pack PCM channel setup parameters and enqueue SND_COMMAND_SETUP_CHANNEL_PCM. */
#include "psz_nitro_arm_v4.h"

s32 SND_SetupChannelPcm(u32 channel_no, u32 format, u32 data_addr, u32 loop_mode,
    u32 loop_start, u32 data_len, u32 volume, u32 vol_shift, u32 timer, u32 pan)
{
    u32 vol_bits = volume << SND_PCM_VOL_SHIFT;
    u32 len_word = vol_bits | (vol_shift << SND_PCM_VOLSHIFT_SHIFT) | data_len;
    return SND_PushCommand(SND_COMMAND_SETUP_CHANNEL_PCM,
        N4_PTR(channel_no | (timer << SND_PCM_TIMER_SHIFT)),
        N4_PTR(data_addr),
        N4_S32(len_word),
        N4_S32((loop_mode << SND_PCM_LOOP_SHIFT) | (format << SND_PCM_FORMAT_SHIFT)
            | (pan << SND_PCM_PAN_SHIFT) | loop_start));
}
