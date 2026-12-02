// FUN_02086a1c - readable. matched: src/arm9/FUN_02086a1c.c
/* Look up a player actor by entity ID and return it only if currently targetable. */
#include <psz_gameplay_v4.h>

void *ActorQuery_GetActivePlayer(s32 actor_id)
{
    FieldActorView *actor = Gp4_CastFieldPlayerEntity(Gp4_FindFieldEntityNode(g_FieldEntityMgr, actor_id));

    if (actor && Gp4_ActorIsTargetable(actor))
        return actor;
    return 0;
}
