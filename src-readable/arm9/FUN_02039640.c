// FUN_02039640 - readable. matched: src/arm9/FUN_02039640.c
/* Deleting destructor for a player actor, releasing combat/mag state and freeing memory. */
#include <psz_game_v6.h>

void *PlayerActor_DtorDelete(G6PlayerActor *actor)
{
    G6PlayerSyncPosRec sync_rec;

    actor->vtable_main = g_PlayerActorVtblMain;
    actor->vtable_sub = g_PlayerActorVtblSub;
    actor->vtable_actor = g_PlayerActorVtblActor;
    PlayerActor_ReleaseCombat(actor);
    PartyActor_NotifyLeave(actor->actor_id, 1);
    AuraMgr_ReleaseByOwner(AuraMgr_GetInstance(), actor->actor_id);
    MagMgr_ReleaseHandle(MagMgr_GetInstance(), actor->mag_secondary);
    actor->mag_secondary = 0;
    MagMgr_ReleaseHandle(MagMgr_GetInstance(), actor->mag_primary);
    actor->mag_primary = 0;
    ActorReg_Unregister(g_PlayerActorRegistry, actor->actor_id);
    PlayerStatus_SaveSlot(actor->status_block, actor->actor_id);
    sync_rec.pos_x = G6_AS_U32(actor->sync_pos.x);
    sync_rec.pos_z = G6_AS_U32(actor->sync_pos.z);
    sync_rec.yaw = actor->yaw;
    sync_rec.reserved = 0;
    PlayerPos_SaveSlot(&sync_rec, actor->actor_id);
    PlayerActor_ReleaseBase(actor);
    psz_free_obj(actor);
    return actor;
}
