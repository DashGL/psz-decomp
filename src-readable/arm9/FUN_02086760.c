// FUN_02086760 - readable. matched: src/arm9/FUN_02086760.c
/* Copy an alive player actor's world position by entity ID, returning 1 on success. */
#include <psz_gameplay_v4.h>

s32 ActorQuery_GetWorldPos(s32 actor_id, VecFx32 *out_pos)
{
    FieldActorView *actor = Gp4_CastFieldPlayerEntity(Gp4_FindFieldEntityNode(g_FieldEntityMgr, actor_id));

    if (actor && Gp4_ActorIsAlive(actor)) {
        VecFx32 pos_copy;
        vec3_copy(&pos_copy, &actor->world_pos);
        *out_pos = pos_copy;
        return 1;
    }
    return 0;
}
