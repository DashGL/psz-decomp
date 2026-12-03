// FUN_0202e6ec - readable. matched: src/arm9/FUN_0202e6ec.c
/* Reset the WCM 802.11 channel scan bitmask to its default enabled-channel pattern. */
#include <psz_nns_arm_v2.h>

void WCMi_ResetChannelMask(void)
{
    WcmWork *work = g_WcmWork;

    work->channel_mask = WCM_DEFAULT_CHANNEL_MASK;
}
