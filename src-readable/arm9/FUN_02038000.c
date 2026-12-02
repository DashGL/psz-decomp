// FUN_02038000 - readable. matched: src/arm9/FUN_02038000.c
/* Teleport a PlayerActor to (pos_x, pos_y, pos_z), syncing prev/render pos and model. */
#include <psz_player.h>

void PlayerBase_TeleportPos(PlayerActor *actor, fx32 pos_x, fx32 pos_y, fx32 pos_z)
{
    actor->pos.x = pos_x;
    actor->prev_pos.x = actor->pos.x;
    actor->render_pos.x = actor->prev_pos.x;
    actor->pos.y = pos_y;
    actor->prev_pos.y = actor->pos.y;
    actor->render_pos.y = actor->prev_pos.y;
    actor->pos.z = pos_z;
    actor->prev_pos.z = actor->pos.z;
    actor->render_pos.z = actor->prev_pos.z;
    if (actor->model)
        PlayerBase_SetPos(actor->model, actor->pos.x, actor->pos.y, actor->pos.z);
}
