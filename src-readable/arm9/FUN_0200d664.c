// FUN_0200d664 - readable. matched: src/arm9/FUN_0200d664.c
/* Reset all channel, capture, and alarm lock bitmasks in the sound resource manager. */
#include <psz_sdk_arm.h>

void NNSi_SndInitResourceMgr(void)
{
    NnsSndResMgr *res_mgr = &g_NnsSndResMgr;

    res_mgr->channel_mask = 0;
    res_mgr->capture_mask = 0;
    res_mgr->alarm_mask = 0;
}
