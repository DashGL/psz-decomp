// FUN_020c1768 - readable. matched: src/arm9/FUN_020c1768.c
/* Release all loaded audio archive, buffer, handle, and stream arrays and reset the audio heap. */
#include "psz_upper_v7.h"

void AudioCtx_ReleaseAllSlots(void)
{
    s32 slot_idx;
    if (g_AudioCtx->data_buffers) {
        for (slot_idx = 0; slot_idx < g_AudioCtx->slot_count; slot_idx++) {
            Audio_CloseArchiveSlot(g_AudioCtx->archive_slots[slot_idx]);
            if (g_AudioCtx->data_buffers[slot_idx]) {
                Upper_FreeArray(g_AudioCtx->data_buffers[slot_idx]);
                g_AudioCtx->data_buffers[slot_idx] = 0;
            }
        }
        if (g_AudioCtx->bank_handles) {
            Upper_FreeArray(g_AudioCtx->bank_handles);
            g_AudioCtx->bank_handles = 0;
        }
        if (g_AudioCtx->archive_slots) {
            Upper_FreeArray(g_AudioCtx->archive_slots);
            g_AudioCtx->archive_slots = 0;
        }
        if (g_AudioCtx->data_buffers) {
            Upper_FreeArray(g_AudioCtx->data_buffers);
            g_AudioCtx->data_buffers = 0;
        }
        g_AudioCtx->slot_count = 0;
    }
    if (g_AudioCtx->stream_records) {
        Upper_FreeArray(g_AudioCtx->stream_records);
        g_AudioCtx->stream_records = 0;
    }
    Audio_ResetHeapSelector(g_AudioCtx->heap_state);
}
