// FUN_020387ac - readable. matched: src/arm9/FUN_020387ac.c
/* Return 1 when the PlayerActor's animation bank is actively loading. */
#include <psz_player.h>

int PlayerBase_IsAnimBankLoading(PlayerActor *actor)
{
    return actor->anim_load_state == PLAYER_ANIM_LOAD_LOADING;
}
