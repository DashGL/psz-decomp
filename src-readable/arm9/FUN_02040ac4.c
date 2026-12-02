// FUN_02040ac4 - readable. matched: src/arm9/FUN_02040ac4.c
/* Reset a 280-byte stage event slot's metadata, origin vector, speeds, and all 10 track items. */
#include <psz_stage_v4.h>

void StageEventSlot_Reset(StageEventSlotV4 *slot)
{
    s32 track_idx;
    slot->slot_id = STAGE_V4_HANDLE_NONE;
    slot->sequence = 0;
    slot->param_a = STAGE_V4_HANDLE_NONE;
    slot->param_b = STAGE_V4_HANDLE_NONE;
    slot->state_a = 0;
    slot->prev_time_a = 0;
    slot->prev_time_b = 0;
    slot->state_b = 0;
    slot->state_c = 0;
    slot->origin = STAGE_V4_LOAD_ZERO_VEC();
    slot->cur_time_a = 0;
    slot->cur_time_b = 0;
    slot->speed_a = FX32_ONE;
    slot->flags_a = 0;
    slot->speed_b = FX32_ONE;
    slot->flags_b = 0;
    slot->flags_c = 0;
    for (track_idx = 0; track_idx < STAGE_EVENT_TRACK_COUNT; track_idx++)
        StageTrackState_ResetV4(&slot->tracks[track_idx]);
}
