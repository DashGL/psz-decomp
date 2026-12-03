// FUN_0202e70c - readable. matched: src/arm9/FUN_0202e70c.c
/* Select the next enabled Wi-Fi channel (1..13) in the WCM scan mask starting from start_ch. */
#include <psz_nns_arm_v2.h>

u16 WCMi_SelectNextChannel(s32 start_ch)
{
    s32 step;
    u32 ch_mask = g_WcmWork->channel_mask;
    s32 probe_ch = start_ch;

    for (step = 0; step < WCM_CHANNEL_COUNT; step++, probe_ch++) {
        if (ch_mask & (1 << ((probe_ch % WCM_CHANNEL_COUNT) + 1)))
            break;
    }
    return NNS2_U16(((start_ch + step) % WCM_CHANNEL_COUNT) + 1);
}
