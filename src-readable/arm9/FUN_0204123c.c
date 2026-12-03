// FUN_0204123c - readable. matched: src/arm9/FUN_0204123c.c
/* Evaluate and dispatch timeline event callbacks across an enemy animation sequence. */
#include "psz_arm9_final_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyAnim_DispatchTimelineEvents(FbSeqActor *actor, FbSeqDescriptor *desc, FbSeqState *seq)
{
    FbSeqActionFn action, tick;
    int cur_frame = FbModel_GetAnimFrame(FB_SEQ_MODEL_AT(actor, seq->slot_index), 0);
    int event_count = desc->count;
    int target_key, target_frame, next_state, idx;

    for (idx = 0; idx < event_count; idx++) {
        FbSeqSlot *slot = &seq->slots[idx];
        int is_done = 1;

        if (slot->state >= 0 && slot->state < 2)
            is_done = 0;
        if (is_done)
            continue;

        FbSeqRecord *rec = &desc->records[idx];
        FbSeqActionEntry *entry = &g_FbTimelineActionTable[rec->action_type];
        int is_idle = !slot->state;

        if (is_idle) {
            target_key = rec->start_key;
            target_frame = rec->start_frame;
            int is_oneshot = !rec->is_ranged;

            if (is_oneshot) {
                next_state = 2;
                action = entry->one_shot;
                tick = g_FbTimelineNoopAction;
            } else {
                next_state = 1;
                action = entry->start;
                tick = g_FbTimelineNoopAction;
            }
        } else {
            int is_active = FB_IS_EQ_ONE(slot->state);

            if (is_active) {
                target_key = rec->end_key;
                target_frame = rec->end_frame;
                next_state = 2;
                action = entry->end;
                tick = entry->tick;
            }
        }

        int was_before = (seq->prev_key < target_key || (seq->prev_key == target_key && seq->prev_frame < target_frame))
                      || ((seq->prev_key == seq->cur_key && cur_frame < seq->prev_frame) && seq->cur_key == target_key);
        int has_reached = (seq->cur_key > target_key || (seq->cur_key == target_key && cur_frame >= target_frame));

        if (was_before && has_reached) {
            if (rec->action_type == 4) {
                int was_zero = !slot->state;

                if (was_zero)
                    FB_SEQ_EVENT_MASK(seq) |= 1u << rec->payload[0];
            }
            slot->state = next_state;
            if (action)
                (actor->*action)(rec, slot);
        } else if (tick)
            (actor->*tick)(rec, slot);

        if (slot->state == 2 && seq->loop_mode) {
            int is_oneshot = !rec->is_ranged;

            if (is_oneshot || (seq->cur_key == rec->start_key && seq->cur_key == rec->end_key)) {
                FbTimelineSlot_Reset(slot);
                slot->state = 0;
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
