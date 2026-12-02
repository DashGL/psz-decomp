// FUN_0203bb38 - readable. matched: src/arm9/FUN_0203bb38.c
/* Scale a PlayerActor's animation speed by an fx32 slow multiplier and set duration. */
#include <psz_player.h>

void PlayerActor_ApplySlow(PlayerActor *actor, u32 scale_fx, u32 duration)
{
    actor->anim_speed = Fx32_ScaleSigned(actor->anim_speed, scale_fx);
    actor->buff_duration = duration;
    actor->net_buff_dirty = 0;
    actor->actor_flags |= PLAYER_FLAG_STATUS_SLOW;
}
