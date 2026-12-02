// FUN_0203807c - readable. matched: src/arm9/FUN_0203807c.c
/* Write the world-space position of a PlayerModel3D. */
#include <psz_player.h>

void PlayerBase_SetPos(PlayerModel3D *model, fx32 pos_x, fx32 pos_y, fx32 pos_z)
{
    model->pos.x = pos_x;
    model->pos.y = pos_y;
    model->pos.z = pos_z;
}
