// FUN_0203bb88 - readable. matched: src/arm9/FUN_0203bb88.c
/* Apply Deband defense-buff power and duration to a PlayerActor. */
#include <psz_player.h>

void PlayerActor_ApplyDeband(PlayerActor *actor, u32 power, u32 duration)
{
    actor->deband_power = power;
    actor->buff_duration = duration;
    actor->net_buff_dirty = 0;
    actor->actor_flags |= PLAYER_FLAG_STATUS_DEBAND;
}
