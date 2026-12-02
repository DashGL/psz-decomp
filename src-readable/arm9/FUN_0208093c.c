// FUN_0208093c - readable. matched: src/arm9/FUN_0208093c.c
/* Reset the actor effect slot timer, mark it active, and unpack sequence step values. */
#include <psz_gameplay_v2.h>

void ActorFxSlot_Start(ActorFxSlot *fx_slot)
{
    if (fx_slot->seq_table && fx_slot->seq_type >= 0 &&
        fx_slot->seq_type < ACTOR_FX_SEQ_TYPE_COUNT) {
        ActorFxSeqTable *seq_tbl;
        ActorFxSeqDesc *seq_desc;
        ActorFxAnimStep *cur_step;
        s32 first_step, step_cnt, step_idx = 0;
        fx_slot->frame_timer = 0;
        fx_slot->active = 1;
        seq_tbl = fx_slot->seq_table;
        seq_desc = &seq_tbl->descs[fx_slot->seq_type];
        first_step = seq_desc->start_idx;
        cur_step = &seq_tbl->steps[first_step];
        step_cnt = seq_desc->step_count;
        if (step_cnt > 0) {
            for (; step_idx < step_cnt; step_idx++, cur_step++)
                fx_slot->step_values[step_idx] = cur_step->value;
        }
    }
}
