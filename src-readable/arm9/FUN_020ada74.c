// FUN_020ada74 - readable. matched: src/arm9/FUN_020ada74.c
/* Resolve field interaction via pending prompt, event trigger, context object, or fallback palette slot 0. */
#include <psz_ui_v6.h>

s32 FieldPlayer_ResolveInteractOrAction(FieldEnemyColObj *actor)
{
    s32 palette_busy = UiV6_ActionPaletteGetState(UiV6_ActionPaletteMgrGet());

    if (UiV6_FieldPromptIsPending(UiV6_FieldPromptMgrGet())) {
        UiV6_FieldPromptConfirm(UiV6_FieldPromptMgrGet());
        actor->interact_flags |= INTERACT_PROMPT_FLAG_DONE;
        actor->interact_timer = 0;
        return 1;
    }
    if (!palette_busy) {
        if (UiV6_FieldHasPendingEvent()) {
            UiV6_FieldEventDispatch(g_FieldInteractEventCtx, INTERACT_EVENT_CMD_8);
            return 1;
        }
        if (UiV6_FieldTryContextAction(actor)) {
            actor->interact_timer = 0;
            return 1;
        }
        if (ActionPalette_ExecContextSlot(actor, 0, 0))
            return 1;
    } else if (ActionPalette_ExecContextSlot(actor, 0, 0))
        return 1;
    return 0;
}
