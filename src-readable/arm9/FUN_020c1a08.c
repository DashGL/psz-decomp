// FUN_020c1a08 - readable. matched: src/arm9/FUN_020c1a08.c
/* Stop audio, reopen the indexed archive slot from path, refresh it, and store its bank handle. */
#include "psz_upper_v7.h"

void AudioCtx_ReopenArchiveSlot(const void *archive_path, u32 slot_idx)
{
    UpperAudioCtx *audio_ctx = g_AudioCtx;
    u32 bank_handle;
    Audio_StopAll(audio_ctx);
    audio_ctx->mute_flag = 0;
    Audio_ReleaseSlot(slot_idx);
    audio_ctx = g_AudioCtx;
    Audio_OpenStreamSlot(UPPER7_AUDIO_REC_AT(audio_ctx->stream_records, slot_idx), archive_path, audio_ctx->archive_slots[slot_idx], 0);
    Audio_RefreshArchiveSlot(g_AudioCtx->archive_slots[slot_idx]);
    Audio_ConfigureArchiveSlot(10, g_AudioCtx->archive_slots[slot_idx]);
    bank_handle = Audio_GetBankHandle(g_AudioCtx->archive_slots[slot_idx]);
    g_AudioCtx->bank_handles[slot_idx] = bank_handle;
}
