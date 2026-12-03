// FUN_02010e80 - readable. matched: src/arm9/FUN_02010e80.c
/* Refill stream audio buffers for an NNS_SndStrm load task, decoding IMA-ADPCM blocks when needed. */
#define FA_SELF_02010E80
#include "psz_arm9_final_a.h"

void FaStrm_ExecLoadTask(FaStrmTask *task)
{
    FaStrmPlayer *player = task->player;
    int do_loop;
    unsigned long buf_offset, rest_size, block_size, block_offset, file_offset, samples, write_size, read_size;
    int ch;

    if (player->finish_flag && player->finish_counter > 0)
        player->finish_counter--;

    rest_size = task->buf_len;
    buf_offset = 0;

    while (rest_size > 0) {
        if (player->finish_flag) {
            for (ch = 0; ch < task->num_channels; ch++)
                MI_CpuFill8(FA_U8_PTR(task->buffer[ch]) + buf_offset, 0, rest_size);
            break;
        }

        {
            unsigned long block_samples = player->block_samples;
            unsigned long block_no = player->cur_sample / block_samples;
            unsigned long available, byte_offset;

            if (block_no < player->num_blocks - 1) {
                block_size = player->block_len;
                available = block_samples;
            } else {
                block_size = player->last_block_len;
                available = player->last_block_samples;
            }

            block_offset = player->cur_sample - block_no * block_samples;
            samples = rest_size;
            if (player->format)
                samples >>= 1;

            if (player->prepare_flag) {
                if (!block_offset)
                    player->prepare_flag = 0;
                else {
                    samples = block_offset;
                    block_offset = 0;
                }
            }

            do_loop = 0;
            if (block_offset + samples >= available) {
                samples = available - block_offset;
                if (block_no >= player->num_blocks - 1) {
                    if (player->loop_flag)
                        do_loop = 1;
                    else
                        player->finish_flag = 1;
                }
            }

            byte_offset = block_offset;
            write_size = samples;
            switch (player->format) {
            case 0:
                read_size = samples;
                break;
            case 1:
                write_size <<= 1;
                read_size = write_size;
                byte_offset = block_offset << 1;
                break;
            case 2:
                read_size = ((block_offset + samples + 1) >> 1) - (block_offset >> 1);
                byte_offset = block_offset >> 1;
                if (!block_offset)
                    read_size += 4;
                else
                    byte_offset += 4;
                write_size <<= 1;
                break;
            }

            file_offset = block_no * player->block_len * player->num_channels + byte_offset;
            file_offset += player->data_offset;

            for (ch = 0; ch < task->num_channels; ch++) {
                u8 *src = FA_U8_PTR(task->buffer[ch]) + buf_offset;
                u8 *dst = src;
                if (ch < player->num_channels) {
                    if (player->format == 2) {
                        FaOs_LockMutex(g_FaStrmAdpcmMutex);
                        src = g_FaStrmThread.adpcm_buf;
                    }
                    {
                        unsigned long bytes_read = player->read_func(player, src, read_size, file_offset + FA_ULONG(ch) * block_size);
                        if (bytes_read != read_size) {
                            write_size = 0;
                            player->finish_flag = 1;
                            samples = 0;
                            do_loop = 0;
                            if (player->format == 2)
                                FaOs_UnlockMutex(g_FaStrmAdpcmMutex);
                            break;
                        }
                    }
                    if (player->format == 2) {
                        FaAdpcmState *hdr = FA_ADPCM_STATE_PTR(g_FaStrmThread.adpcm_buf);
                        u8 *encoded = FA_U8_PTR(hdr);
                        s16 *out_pcm = FA_S16_PTR(dst);
                        unsigned long sample_idx;
                        unsigned long sample_end = block_offset + samples;
                        FaAdpcmState *adpcm = &player->adpcm[ch];

                        if (!block_offset) {
                            encoded = FA_U8_PTR(hdr + 1);
                            *adpcm = *hdr;
                        }
                        sample_idx = block_offset;
                        if (block_offset & 1) {
                            *out_pcm++ = FaStrm_DecodeAdpcmSample(adpcm, (FA_INT(*encoded) >> 4) & 0xf);
                            sample_idx++;
                            encoded++;
                        }
                        while (sample_idx < (sample_end & ~1u)) {
                            *out_pcm++ = FaStrm_DecodeAdpcmSample(adpcm, *encoded & 0xf);
                            *out_pcm++ = FaStrm_DecodeAdpcmSample(adpcm, (FA_INT(*encoded) >> 4) & 0xf);
                            sample_idx += 2;
                            encoded++;
                        }
                        if (sample_idx < sample_end)
                            *out_pcm = FaStrm_DecodeAdpcmSample(adpcm, *encoded & 0xf);
                        FaOs_UnlockMutex(g_FaStrmAdpcmMutex);
                    }
                } else if (player->mono_flag)
                    MI_CpuFill8(src, 0, write_size);
                else
                    MI_CpuCopy8(FA_U8_PTR(task->buffer[0]) + buf_offset, src, write_size);
            }

            if (player->prepare_flag)
                player->prepare_flag = 0;
            else {
                if (do_loop)
                    player->cur_sample = player->loop_start;
                else
                    player->cur_sample += samples;
                buf_offset += write_size;
                rest_size -= write_size;
                if (player->finish_flag && player->next_callback)
                    FaStrm_NotifyNext(player);
            }
        }
    }

    if (player->strm_callback)
        player->strm_callback(task->status, task->num_channels, task->buffer, task->buf_len,
                              !player->format ? FA_STRM_FMT_PCM8 : FA_STRM_FMT_PCM16,
                              player->strm_callback_arg);

    for (ch = 0; ch < task->num_channels; ch++)
        DC_FlushRange(task->buffer[ch], task->buf_len);

    if (!task->status)
        player->alloc_flag = 1;
}
