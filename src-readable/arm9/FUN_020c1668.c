// FUN_020c1668 - readable. matched: src/arm9/FUN_020c1668.c
/* Tick NitroSound playback, advance active fade timers, and clear finished one-shot slots. */
#include <psz_engine_v5.h>

void SoundMgr_Update(SoundMgr *mgr)
{
    s32 fade_idx;
    s32 oneshot_idx;

    NNS_SndMain();
    if (mgr->paused)
        return;
    for (fade_idx = 0; fade_idx < SOUND_SLOT_COUNT; ++fade_idx) {
        SoundFadeSlot *fade_slot = &mgr->fade_slots[fade_idx];

        if (ENG5_NE_BOOL(fade_slot->handle, 0)) {
            s32 remain = fade_slot->remain_frames;

            if (remain > 0) {
                --remain;
                fade_slot->remain_frames = remain;
                if (!remain) {
                    NNS_SndPlayerStopSeq(&fade_slot->handle, 0);
                    fade_slot->track_id = -1;
                }
            }
        }
    }
    for (oneshot_idx = 0; oneshot_idx < SOUND_SLOT_COUNT; ++oneshot_idx) {
        SoundOneShotSlot *oneshot = &mgr->oneshot_slots[oneshot_idx];

        if (ENG5_NE_BOOL(oneshot->active_flag, 0))
            oneshot->track_id = -1;
    }
}
