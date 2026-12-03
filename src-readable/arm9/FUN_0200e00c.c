// FUN_0200e00c - readable. matched: src/arm9/FUN_0200e00c.c
/* Initialize a NitroSystem sound stream object and the global stream list on first use. */
#include <psz_sdk_arm_v3.h>

void NNS_SndStrmInit(NnsV3SndStrm *strm)
{
    if (!g_NnsSndStrmListInited) {
        NNS_FndInitList(&g_NnsSndStrmList, 0);
        g_NnsSndStrmListInited = 1;
    }
    strm->timer_cb = NNSi_SndStrmOnTimer;
    strm->timer_arg = strm;
    strm->alarm_cb = NNSi_SndStrmOnAlarm;
    strm->alarm_arg = strm;
    strm->ch_bit_mask = 0;
    strm->num_channels = 0;
    strm->active_flag = 0;
    strm->start_flag = 0;
}
