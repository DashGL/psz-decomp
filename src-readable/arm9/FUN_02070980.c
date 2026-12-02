// FUN_02070980 - readable. matched: src/arm9/FUN_02070980.c
/* Trigger a player emote animation (indices 0..8), choosing blended or direct playback by emote. */
#include <psz_gameplay_v5.h>

void PlayerActor_StartEmoteAction(PlayerActor *actor, s32 emote_id, u16 facing_ang)
{
    switch (emote_id) {
    case 2:
    case 3:
    case 6:
    case 7:
        if (PlayerActor_PlayBlendedAction(actor, g_PlayerEmoteAnimTable[emote_id], actor->anim_bank_a, 4)) {
            PlayerActor_ResetAnimPhase(actor, 0);
            actor->heading = facing_ang;
            actor->target_heading = actor->heading;
            actor->state = PLAYER_STATE_EMOTE;
            actor->emote_idx = GP5_AS_S8(emote_id);
        }
        break;
    case 0:
    case 1:
    case 4:
    case 5:
    case 8:
        if (PlayerActor_PlayAction(actor, g_PlayerEmoteAnimTable[emote_id], actor->anim_bank_a, 0)) {
            PlayerActor_ResetAnimPhase(actor, 0);
            actor->heading = facing_ang;
            actor->target_heading = actor->heading;
            actor->state = PLAYER_STATE_EMOTE;
            actor->emote_idx = GP5_AS_S8(emote_id);
        }
        break;
    }
}
