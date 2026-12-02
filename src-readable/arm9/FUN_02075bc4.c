// FUN_02075bc4 - readable. matched: src/arm9/FUN_02075bc4.c
/* Release an active player actor's attached effects, combat state, and minimap marker. */
#include <psz_gameplay_v5.h>

void FieldActor_ReleaseAndRestore(PlayerActor *actor)
{
    if (actor->state == PLAYER_STATE_STATUS_CLEAR)
        PlayerActor_ClearStatusSlots(actor);
    actor->sub_timer = 0;
    actor->emote_idx = -1;
    if (actor->attached_fx) {
        FieldEffect_Release(actor->attached_fx);
        actor->attached_fx = 0;
    }
    PlayerActor_ClearHitbox(actor);
    FieldActorMgr_UnbindSlot(FieldActorMgr_GetInstance(), actor->party_slot);
    PlayerActor_ResetCombatFlags(actor);
    PlayerActor_SetTargetLock(actor, 0);
    actor->actor_flags &= ~8u;
    actor->actor_flags |= 2u;
    actor->actor_flags |= 1u;
    FieldActor_ResetCollision(actor);
    if (g_FieldMinimapMgr)
        FieldMinimap_RemoveMarker(g_FieldMinimapMgr, actor->actor_slot_byte);
}
