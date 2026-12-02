// FUN_02095ae0 - readable. matched: src/arm9/FUN_02095ae0.c
/* Clear the UI active flag bit (bit 2) on a UiPlayerActor. */
#include <psz_msg_ui.h>

void UiPlayer_ClearUiActiveFlag(UiPlayerActor *actor)
{
    actor->ui_state_flags &= ~UI_ACTOR_UI_FLAG_ACTIVE;
}
