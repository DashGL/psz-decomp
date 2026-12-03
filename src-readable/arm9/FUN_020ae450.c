// FUN_020ae450 - readable. matched: src/arm9/FUN_020ae450.c
/* Check whether the actor's animation frame falls within the combo timing window and trigger the chained attack. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void CombatActor_TryChainCombo(G8ComboActor *actor, int input_mask)
{
    G8ComboTimingEntry *timing = G8Combo_GetTimingEntry(actor, actor->combo_id);
    s32 cur_frame;
    if (!timing)
        return;
    if (!actor->anim_ctrl)
        return;
    if (actor->check_combo_state()) {
        u8 sub = actor->sub_state;
        if (sub == 8 && sub == 0x0b)
            return;
    }
    cur_frame = G8Anim_GetCurrentFrameFx(actor->anim_ctrl, 0);
    if ((timing->window_start << FX32_SHIFT) <= cur_frame &&
        cur_frame <= (timing->window_end << FX32_SHIFT)) {
        actor->action_flags &= ~G8_COMBO_FLAG_WINDOW_CLEAR;
        actor->current_chain = actor->next_chain;
        switch (input_mask) {
        case G8_COMBO_INPUT_A:
            G8CombatActor_ChainAttack(actor, 0);
            break;
        case G8_COMBO_INPUT_B:
            G8CombatActor_ChainAttack(actor, 1);
            break;
        case G8_COMBO_INPUT_TECH:
            G8CombatActor_ChainAttack(actor, 2);
            break;
        }
    } else
        actor->queued_input = 0;
}

#ifdef __cplusplus
}
#endif
