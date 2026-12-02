// FUN_020a13a0 - readable. matched: src/arm9/FUN_020a13a0.c
/* Convert a frame duration to seconds and record the minimum clear time for mapped stage IDs. */
#include <psz_ui_v3.h>

void PlayRecord_RecordClearSeconds(void *stats, u32 stage_id, u32 frames)
{
    u32 slot_idx = stage_id - PLAY_RECORD_CLEAR_ID_BASE;

    if (slot_idx < PLAY_RECORD_CLEAR_ID_COUNT) {
        u32 seconds = rt_sdiv_rem(frames, PLAY_RECORD_FRAMES_PER_SEC);

        if (seconds)
            PlayRecord_UpdateMinByteStat(stats, g_PlayRecordClearStatMap[slot_idx], seconds);
    }
}
