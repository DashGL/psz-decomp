// FUN_02094594 - readable. matched: src/arm9/FUN_02094594.c
/* Sync a field actor's heading, invoke its post-sync virtual hook, and broadcast position if requested. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void FieldActor_SyncHeadingAndPos(G8HeadingSyncActor *actor)
{
    if (actor) {
        int sync_mode = G8Actor_QuerySyncMode(actor);
        G8Actor_ApplyHeading(actor, actor->target_yaw, sync_mode);
        actor->on_heading_synced();
        if (actor->should_broadcast_pos())
            G8NetSync_SendActorPos(&g_G8NetSyncChannel, actor->actor_id, &actor->pos, actor->current_yaw);
    }
}

#ifdef __cplusplus
}
#endif
