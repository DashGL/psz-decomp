// FUN_0200e10c - readable. matched: src/arm9/FUN_0200e10c.c
/* Configure an NNSSndStrm instance, set up PCM channels and periodic alarm, and run initial buffer fill. */
#include "psz_sdk_arm_v4.h"

s32 NNS_SndStrmSetup(NnsV4SndStrm *strm, s32 format, s32 buf_addr, s32 buf_len,
                     s32 timer, s32 interval, s32 callback, s32 cb_arg)
{
    s32 alarm_tick;
    s32 ch_idx;

    if (strm->active_flag)
        NNS_V4_SndStrmStopInternal(strm);
    {
        u32 block_cnt = SDK_V4_U32(buf_len) / (SDK_V4_U32(interval * 32) * SDK_V4_U32(strm->num_channels));
        u32 ch_buf_size = (block_cnt * interval) << 5;
        strm->ch_buf_len = ch_buf_size;
        alarm_tick = (SDK_V4_U32(timer) * ((format == NNS_V4_SND_STRM_FMT_PCM16) ? (ch_buf_size >> 1) : ch_buf_size))
            / SDK_V4_U32(interval);
    }
    strm->alarm_no = NNS_V4_SndAllocAlarm();
    if (strm->alarm_no < 0)
        return 0;
    for (ch_idx = 0; ch_idx < strm->num_channels; ch_idx++) {
        u8 ch_no = strm->ch_no_list[ch_idx];
        g_NnsV4SndStrmChInfo[ch_no].buf_addr = strm->ch_buf_len * ch_idx + buf_addr;
        g_NnsV4SndStrmChInfo[ch_no].volume = 0;
        NITRO_V4_SndSetupChannelPcm(ch_no, format, g_NnsV4SndStrmChInfo[ch_no].buf_addr,
                                    1, 0, strm->ch_buf_len >> 2, 0x7f, 0, timer << 5, 0x40);
    }
    NITRO_V4_SndSetupAlarm(strm->alarm_no, alarm_tick, alarm_tick, NNS_V4_SndStrmAlarmHandler, strm);
    NNS_V4_FndAppendListObject(&g_NnsV4SndStrmActiveList, strm);
    strm->format = format;
    strm->interval = interval;
    strm->callback = callback;
    strm->callback_arg = cb_arg;
    strm->cur_buf_index = 0;
    strm->volume = 0;
    strm->active_flag = 1;
    {
        s32 irq_state = NITRO_V4_OsDisableInterrupts();
        strm->interval = 1;
        NNS_V4_SndStrmOnAlarm(strm, 0);
        strm->interval = interval;
        NITRO_V4_OsRestoreInterrupts(irq_state);
    }
    return 1;
}
