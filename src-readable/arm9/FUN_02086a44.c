// FUN_02086a44 - readable. matched: src/arm9/FUN_02086a44.c
/* Return 1 if an entity ID resolves to either a targetable player actor or a valid NPC actor. */
#include <psz_gameplay_v4.h>

s32 ActorQuery_IsValidTargetId(s32 actor_id)
{
    if (Gp4_ActorIdIsPlayer(actor_id)) {
        if (ActorQuery_GetActivePlayer(actor_id))
            return 1;
        return 0;
    }
    if (Gp4_ActorIdIsNpc(actor_id)) {
        if (Gp4_CastFieldNpcEntity(Gp4_FindFieldEntityNode(g_FieldEntityMgr, actor_id)))
            return 1;
        return 0;
    }
    return 0;
}
