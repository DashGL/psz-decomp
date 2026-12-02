// FUN_0203e418 - readable. matched: src/arm9/FUN_0203e418.c
/* End the player's special event handle and reset it to sentinel when in action state 8. */
#include <psz_stage_ext.h>

void PlayerActor_FinishSpecialEvt(PlayerActorExt *actor)
{
    if (actor->action_state == PLAYER_ACTION_STATE_SPECIAL) {
        StageExt_PlayerEndEvent(actor, actor->event_handle);
        actor->event_handle = STAGE_EXT_SENTINEL_NONE;
    }
}
