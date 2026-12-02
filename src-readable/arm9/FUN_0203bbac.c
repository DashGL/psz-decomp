// FUN_0203bbac - readable. matched: src/arm9/FUN_0203bbac.c
/* Trigger Jellen visual FX via virtual slot 53 and set duration and status flag. */
#include <psz_player.h>

#ifdef __cplusplus
extern "C" {
#endif

void PlayerActor_ApplyJellen(PlayerActorVtableCpp *actor, int duration)
{
    actor->set_status_fx(duration, 0, 1);
    actor->buff_duration = duration;
    actor->net_buff_dirty = 0;
    actor->actor_flags |= PLAYER_FLAG_STATUS_JELLEN;
}

#ifdef __cplusplus
}
#endif
