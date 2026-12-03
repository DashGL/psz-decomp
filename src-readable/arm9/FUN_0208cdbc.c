// FUN_0208cdbc - readable. matched: src/arm9/FUN_0208cdbc.c
/* Handle incoming network aura-mode start, activate, and end commands for the addressed party actor. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void PartyNet_HandleAuraPacket(G8AuraNetPacket *pkt)
{
    G8AuraSyncActor *target;
    VecFx32 actor_pos;
    if (G8Party_IsMemberValid(pkt->actor_id) != 1)
        return;
    target = G8_AS_AURA_SYNC_ACTOR(G8Party_FindActorById(pkt->actor_id));
    if (!target)
        return;
    vec3_set(&actor_pos, target->pos.x, target->pos.y, target->pos.z);
    switch (pkt->sub_cmd) {
    case 0:
        if (target->actor_state == G8_AURA_STATE_ACTIVE)
            return;
        if (G8Actor_IsStaggered(target))
            return;
        if (G8_ENUM_BOOL(target->flags & G8_AURA_FLAG_BLOCKED))
            return;
        G8StageFx_NotifyPos(target, &target->pos);
        target->set_aura_heading(pkt->yaw, 2);
        if (!G8Actor_StartAuraMode(target, &actor_pos, pkt->yaw, pkt->mode))
            target->flags |= G8_AURA_FLAG_PENDING;
        break;
    case 1:
        if (target->actor_state == G8_AURA_STATE_ACTIVE)
            FieldActor_ActivateAuraMode(G8_AS_AURA_MODE_ACTOR(target), &actor_pos, pkt->yaw, pkt->mode);
        break;
    case 2:
        if (target->actor_state == G8_AURA_STATE_ACTIVE)
            G8Actor_EndAuraMode(target);
        break;
    }
}

#ifdef __cplusplus
}
#endif
