// FUN_02094ab0 - readable. matched: src/arm9/FUN_02094ab0.c
/* Reset a player actor sound controller handle to UI_ACTOR_SOUND_HANDLE_NONE (-1). */
#include <psz_msg_ui.h>

void UiActorSound_ResetHandle(UiActorSoundCtrl *sound_ctrl)
{
    sound_ctrl->se_handle = UI_ACTOR_SOUND_HANDLE_NONE;
}
