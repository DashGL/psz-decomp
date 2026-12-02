// FUN_02038084 - readable. matched: src/arm9/FUN_02038084.c
// Sets both facing and movement yaw on a player actor and updates its 3D model rotation.

#include <psz_player.h>

void PlayerBase_SetYaw(PlayerActor *actor, u16 angle) {
    actor->yaw = angle;
    actor->move_yaw = angle;
    if (actor->model)
        PlayerModel_SetYaw(actor->model, actor->yaw);
}
