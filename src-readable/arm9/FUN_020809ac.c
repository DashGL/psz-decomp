// FUN_020809ac - readable. matched: src/arm9/FUN_020809ac.c
/* Advance an animation-timeline event runner across its track slots, spawning 272-byte event objects at trigger frames. */
#include "psz_game_v8.h"

#pragma always_inline on

#ifdef __cplusplus
extern "C" {
#endif

void AnimTrackRunner_Tick(G8AnimTrackRunner *runner)
{
    int base_idx;
    G8AnimTrackActor *owner;
    G8AnimTrackData *track_data, *param_data;
    G8AnimTrackEvent *evt;
    G8AnimTrackBase3 *base_tbl;
    G8AnimTrackDesc *desc;
    int slot_count, slot_idx, cur_frame;
    void *evt_mem;
    if (!runner->active)
        return;
    owner = G8_AS_ANIM_TRACK_ACTOR(G8PartyActor_FindById(runner->actor_id));
    if (!owner) {
        G8AnimTrack_Stop(runner, 1);
        return;
    }
    if (!owner->anim_ctrl) {
        G8AnimTrack_Stop(runner, 1);
        return;
    }
    if (G8AnimCtrl_IsAdvancing(owner->anim_ctrl, 0))
        runner->cur_frame_fx += owner->frame_step;
    runner->active = 0;
    desc = &runner->data->descs[runner->desc_index];
    slot_count = desc->slot_count;
    cur_frame = runner->cur_frame_fx >> FX32_SHIFT;
    for (slot_idx = 0; slot_idx < slot_count; ++slot_idx) {
        s8 *slot_cursor = &runner->track_slots[slot_idx];
        if (*slot_cursor == -1)
            continue;
        runner->active = 1;
        for (;;) {
            track_data = runner->data;
            evt = &track_data->events[*slot_cursor];
            if (G8_AS_U32(cur_frame) < evt->trigger_frame)
                break;
            base_tbl = track_data->bases;
            base_idx = G8_ANIM_BASE_OFFSET(desc->base_index + slot_idx);
            evt_mem = psz_new(G8_ANIM_EVENT_OBJ_SIZE);
            if (evt_mem) {
                param_data = runner->data;
                G8AnimEvent_Init(evt_mem, evt, G8_ANIM_BASE_AT(base_tbl, base_idx),
                                 &param_data->param_a[evt->param_a_idx],
                                 &param_data->param_b[evt->param_b_idx],
                                 &param_data->param_c[evt->param_c_idx],
                                 runner->actor_id, runner->user_ctx);
            }
            if (!G8_AnimEventIsLast(evt))
                ++(*slot_cursor);
            else {
                *slot_cursor = -1;
                break;
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
