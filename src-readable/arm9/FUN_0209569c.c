// FUN_0209569c - readable. matched: src/arm9/FUN_0209569c.c
/* Enter a special/PA action and register hit-step callbacks for all active PA hit slots. */
#include <psz_msg_ui.h>

void UiPlayer_StartSpecialAnim(UiPlayerActor *actor, int skill_id, int action_arg)
{
    if (!PlayerActor_IsInAnimLoadState(actor)) {
        UiPaAnimEntry *pa_entry;
        u32 slot_idx;

        PlayerAction_EnterSpecial(actor, skill_id, action_arg);
        pa_entry = PlayerBase_GetPAAnimEntry(actor, actor->active_pa_id);
        actor->hit_step_flag = 0;
        if (pa_entry) {
            for (slot_idx = 0; slot_idx < UI_ACTOR_PA_HIT_SLOTS; slot_idx++) {
                if (pa_entry->hit_slots[slot_idx] != UI_ACTOR_PA_HIT_UNUSED)
                    PlayerActor_SetHitHistory(actor, slot_idx, UiPlayer_OnPaHitStep);
            }
        }
    }
}
