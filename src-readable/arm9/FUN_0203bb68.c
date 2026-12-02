// FUN_0203bb68 - readable. matched: src/arm9/FUN_0203bb68.c
/* Apply the freeze status duration and flag on a PlayerActor. */
#include <psz_player.h>

void PlayerActor_ApplyFreeze(PlayerActor *actor, u32 duration)
{
    actor->buff_duration = duration;
    actor->net_buff_dirty = 0;
    actor->actor_flags |= PLAYER_FLAG_STATUS_FREEZE;
}
