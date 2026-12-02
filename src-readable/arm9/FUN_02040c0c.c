// FUN_02040c0c - readable. matched: src/arm9/FUN_02040c0c.c
/* Bind and initialize a stage event track slot for the given actor slot, event kind, and speed. */
#include <psz_stage_ext.h>

void StageEvent_StartTrack(StageEventCtrl *ctrl, s32 slot_idx, s32 kind_id, s32 speed_val, u32 extra_arg)
{
    EventDataSet *ev_data = ctrl->event_data;
    EventTrackSlot *track = ctrl->tracks + slot_idx;
    EventKindDesc *kind_desc;
    s32 chan_count;
    s32 chan_idx;
    StageExt_EventSlotUnbind(ctrl, track);
    StageExt_EventSlotClear(track);
    kind_desc = ev_data->kinds + kind_id;
    if (speed_val < 0) {
        track->ctrl_flags |= STAGE_EVENT_TRACK_FLAG_INIT;
        speed_val = FX32_ONE;
    }
    track->kind_desc = kind_desc;
    track->actor_slot = slot_idx;
    track->kind_id = kind_id;
    track->speed_val = speed_val;
    track->extra_arg = extra_arg;
    chan_count = kind_desc->sub_count;
    for (chan_idx = 0; chan_idx < chan_count; chan_idx++)
        track->channels[chan_idx].active = 0;
}
