// FUN_0203bad8 - readable. matched: src/arm9/FUN_0203bad8.c
/* Queue a 4-byte emote payload and duration on a PlayerActor and flag status sync. */
#include <psz_player.h>

void PlayerActor_ApplyPendingEmote(PlayerActor *actor, const u8 *emote_bytes, u32 duration)
{
    actor->pending_emote[0] = emote_bytes[0];
    actor->pending_emote[1] = emote_bytes[1];
    actor->pending_emote[2] = emote_bytes[2];
    actor->pending_emote[3] = emote_bytes[3];
    actor->buff_duration = duration;
    actor->net_buff_dirty = 0;
    actor->actor_flags |= PLAYER_FLAG_STATUS_EMOTE;
}
