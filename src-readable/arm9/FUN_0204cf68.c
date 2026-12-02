// FUN_0204cf68 - readable. matched: src/arm9/FUN_0204cf68.c
/* Advance a 3-step combat combo state, reset timers/position, toggle hand, and sync motion. */
#include <psz_combat.h>

void CombatCombo_AdvanceStep(CombatComboState *combo, u32 action_param, void *target)
{
    if (combo->step < COMBAT_COMBO_MAX_STEP) {
        combo->step++;
        combo->active = 1;
        combo->lock_target = COMBAT_INVALID_INDEX;
        combo->step_timer = 0;
        CombatVec3_Assign(&combo->cur_pos, &combo->target_pos);
        combo->hand_toggle = (combo->hand_toggle == 0);
        combo->hit_count = 0;
        combo->action_param = action_param;
        CombatCombo_ApplyMotion(combo, target);
        CombatCombo_SyncVisual(combo);
    }
}
