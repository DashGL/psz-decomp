// FUN_0203bb14 - readable. matched: src/arm9/FUN_0203bb14.c
/* Apply Shifta attack-buff power and duration to a PlayerActor. */
#include <psz_player.h>

void PlayerActor_ApplyShifta(PlayerActor *actor, u32 power, u32 duration)
{
    actor->shifta_power = power;
    actor->buff_duration = duration;
    actor->net_buff_dirty = 0;
    actor->actor_flags |= PLAYER_FLAG_STATUS_SHIFTA;
}
