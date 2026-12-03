// FUN_0200e46c - readable. matched: src/arm9/FUN_0200e46c.c
/* Compute per-channel slice buffer pointers, invoke the stream callback, and advance the block index. */
#include <psz_sdk_arm_v3.h>

void NNSi_SndStrmUpdateBuffer(NnsV3SndStrmUpdateView *strm, s32 status)
{
    u32 block_len = strm->ch_buf_len / strm->interval;
    s32 block_offset = block_len * strm->cur_buffer;
    s32 ch_idx = 0;

    for (; ch_idx < strm->num_channels; ch_idx++)
        g_NnsSndStrmBufPtrs[ch_idx] = g_NnsSndStrmChannels[strm->channel_no[ch_idx]].buffer_addr - (-block_offset);
    strm->callback(status, strm->num_channels, g_NnsSndStrmBufPtrs, block_len, strm->format, strm->callback_arg);
    strm->cur_buffer++;
    if (strm->cur_buffer >= SDK_V3_S32(strm->interval))
        strm->cur_buffer = 0;
}
