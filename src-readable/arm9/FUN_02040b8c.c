// FUN_02040b8c - readable. matched: src/arm9/FUN_02040b8c.c
/* Finalize active stage event sequence slots by dispatching each slot's member handler and marking done. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

void StageEventSeq_FinishSlotsV5(StageEventReceiverCppV5 *receiver, StageEventStateV5 *state)
{
    StageEventSeqV5 *seq = state->seq;

    if (seq) {
        s32 rec_count = seq->count;
        s32 slot_idx;
        for (slot_idx = 0; slot_idx < rec_count; slot_idx++) {
            StageEventRecV5 *rec = &seq->records[slot_idx];
            StageEventSlotStateV5 *slot = &state->slots[slot_idx];
            if (STAGE_V5_IS_EQ_BOOL(slot->status, 1)) {
                StageEventDispatchEntryV5 *entry = &g_StageEventHandlerTableV5[rec->handler_idx];
                StageEventHandlerPmfV5 handler = entry->handler;
                if (handler)
                    (receiver->*handler)(rec, slot);
            }
            slot->status = 2;
        }
    }
}

#ifdef __cplusplus
}
#endif
