// FUN_020866b4 - readable. matched: src/arm9/FUN_020866b4.c
/* Resolve a world-space position vector for a player, enemy, or field object by actor ID. */
#include <psz_game_v6.h>

s32 ActorSpatial_GetWorldPosition(s32 actor_id, VecFx32 *out_pos)
{
    VecFx32 player_pos;
    VecFx32 obj_pos;

    if (ActorId_IsPlayer(actor_id)) {
        G6PlayerActor *player = ActorReg_GetPlayer(ActorReg_FindSlot(g_ActorRegistry, actor_id));
        if (player && PlayerActor_IsActive(player)) {
            vec3_copy(&player_pos, &player->world_pos);
            *out_pos = player_pos;
            return 1;
        }
    } else if (ActorId_IsEnemy(actor_id)) {
        G6EnemyActorPos *enemy = ActorReg_GetEnemy(ActorReg_FindSlot(g_ActorRegistry, actor_id));
        if (enemy) {
            *out_pos = enemy->pos;
            return 1;
        }
    } else if (ActorId_IsObject(actor_id)) {
        void *field_obj = ActorReg_GetObject(ActorReg_FindSlot(g_ActorRegistry, actor_id));
        if (field_obj) {
            G6_VTABLE_READ_POS(field_obj, &obj_pos);
            *out_pos = obj_pos;
            return 1;
        }
    }
    return 0;
}
