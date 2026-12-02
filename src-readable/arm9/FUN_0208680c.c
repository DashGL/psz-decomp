// FUN_0208680c - readable. matched: src/arm9/FUN_0208680c.c
/* Compute an alive player actor's per-frame displacement vector (cur_pos - prev_pos). */
#include <psz_gameplay_v4.h>

s32 ActorQuery_GetVelocityDelta(s32 actor_id, VecFx32 *out_delta)
{
    FieldActorView *actor = Gp4_CastFieldPlayerEntity(Gp4_FindFieldEntityNode(g_FieldEntityMgrUnk, actor_id));

    if (actor && Gp4_ActorIsAlive(actor)) {
        out_delta->x = actor->cur_pos.x - actor->prev_pos.x;
        out_delta->y = actor->cur_pos.y - actor->prev_pos.y;
        out_delta->z = actor->cur_pos.z - actor->prev_pos.z;
        return 1;
    }
    return 0;
}
