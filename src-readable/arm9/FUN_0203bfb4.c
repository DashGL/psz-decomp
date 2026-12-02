// FUN_0203bfb4 - readable. matched: src/arm9/FUN_0203bfb4.c
/* Release all three active player effect slots and tear down any bound UI widget. */
#include <psz_stage_ext.h>

void PlayerActor_CancelEffects(PlayerActorExt *actor)
{
    s32 slot_idx;
    for (slot_idx = 0; slot_idx < PLAYER_EFFECT_SLOT_COUNT; slot_idx++) {
        if (actor->effect_slots[slot_idx]) {
            StageExt_PlayerReleaseFx(actor->effect_slots[slot_idx]);
            actor->effect_slots[slot_idx] = 0;
        }
    }
    if (actor->ui_widget) {
        StageExt_UiWidgetRelease(actor->ui_widget);
        actor->ui_widget = 0;
        StageExt_PlayerSetMotionMode(actor, 1);
        actor->action_state = PLAYER_ACTION_STATE_RESET;
    }
}
