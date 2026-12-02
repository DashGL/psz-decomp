// FUN_020c1e64 - readable. matched: src/arm9/FUN_020c1e64.c
/* Reset all three track slots in SoundManager and stop their active handles. */
#include <psz_engine_v3.h>

void SoundMgr_StopAllTrackSlots(SoundManager *mgr)
{
    s32 slot_idx = 0;
    s32 invalid_id = slot_idx - 1;

    while (slot_idx < SOUND_TRACK_SLOT_COUNT) {
        mgr->track_slots[slot_idx].track_id = invalid_id;
        mgr->track_slots[slot_idx].state = 0;
        SndHandle_Stop(&mgr->track_slots[slot_idx].handle, 0);
        slot_idx++;
    }
}
