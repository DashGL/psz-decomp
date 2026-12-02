// FUN_02070c58 - readable. matched: src/arm9/FUN_02070c58.c
/* Advance the dynamic BGM sequencer at measure boundaries and switch between normal, battle, and boss tracks. */
#include <psz_game_v6.h>

void BgmSequencer_AdvanceMeasure(G6BgmSequencer *seq)
{
    s16 seq_flag;
    s32 cur_mode;
    s32 **measure_tbl;

    if (!seq->mode)
        return;
    seq_flag = 0;
    Sound_ReadSeqVar(16, &seq_flag);
    if (seq_flag != 1)
        return;
    if (!seq->measure_tick) {
        cur_mode = seq->mode;
        if (G6_IN_RANGE_U32(cur_mode, 1, 1)) {
            measure_tbl = seq->cfg->measure_tables;
            seq->measure_limit = measure_tbl[cur_mode - 1][seq->normal_step];
        } else if (G6_IN_RANGE_U32(cur_mode, 3, 1)) {
            measure_tbl = seq->cfg->measure_tables;
            seq->measure_limit = measure_tbl[cur_mode - 1][seq->trans_step];
        } else if (cur_mode == 5) {
            measure_tbl = seq->cfg->measure_tables;
            seq->measure_limit = measure_tbl[cur_mode - 1][seq->boss_step];
        } else if (G6_IN_RANGE_U32(cur_mode, 6, 1)) {
            measure_tbl = seq->cfg->measure_tables;
            seq->measure_limit = measure_tbl[cur_mode - 1][0];
        }
    }
    if (seq->measure_limit <= seq->measure_tick) {
        s32 state_changed;
        Sound_WriteSeqVar(16, 0);
        state_changed = 0;
        if (G6_ENUM_BOOL(g_BgmBattleStateMgr)) {
            s32 battle_kind;
            s32 battle_active = BgmBattle_QueryState(g_BgmBattleStateMgr, &battle_kind);
            if ((battle_kind == 2 && !seq->boss_active) ||
                (battle_kind != 2 && seq->boss_active && seq->mode == 5)) {
                seq->boss_active = !seq->boss_active;
                state_changed = 1;
            } else if ((seq->mode == 1 && battle_active) || (seq->mode == 2 && !battle_active))
                state_changed = 1;
        }
        cur_mode = seq->mode;
        if (cur_mode == 3 || cur_mode == 4 || cur_mode == 6 || cur_mode == 7 || state_changed)
            BgmSequencer_PickTransition(seq);
        else if (cur_mode == 5) {
            seq->boss_step++;
            if (seq->boss_step >= seq->cfg->boss_loop_len)
                seq->boss_step = 0;
            seq->current_seq_id = seq->boss_step + seq->cfg->boss_base_id;
        } else {
            seq->normal_step++;
            if (seq->normal_step >= seq->cfg->normal_loop_len)
                seq->normal_step = 0;
            seq->current_seq_id = (seq->mode == 2 ? seq->cfg->battle_base_id : seq->cfg->normal_base_id)
                                  + seq->normal_step;
        }
        seq->trans_step = BgmSequencer_RollTransitionStep(seq);
        Sound_PlayBgmSeq(seq->current_seq_id, 5);
        seq->measure_tick = 0;
    } else
        seq->measure_tick++;
}
