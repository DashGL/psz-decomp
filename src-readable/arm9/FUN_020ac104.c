// FUN_020ac104 - readable. matched: src/arm9/FUN_020ac104.c
/* Check whether an enemy's projected forward step lands on valid floor, probing +/- turns if obstructed. */
#include "psz_game_v10.h"

int EnemyNav_SteerAroundObstacle(G10EnemyNavActor *actor)
{
    VecFx32 next_pos, probe_pos;
    u16 right_yaw = 0;
    u16 left_yaw = 0;
    int can_move = 1;
    int right_ok, left_ok;

    next_pos = actor->pos;
    {
        int sin_idx = G10_AS_INT(actor->move_yaw) >> 4;
        next_pos.x += (G10_SinCosTableDat[sin_idx * 2] * actor->forward_speed) >> 12;
        next_pos.z += (G10_SinCosTableDat[sin_idx * 2 + 1] * actor->forward_speed) >> 12;
    }
    next_pos.x += actor->push_x;
    next_pos.z += actor->push_z;
    probe_pos.x = next_pos.x;
    probe_pos.y = next_pos.y;
    probe_pos.z = next_pos.z;
    if (!G10_FloorCheckValid(&probe_pos, 0x100)) {
        right_ok = G10_NavProbeTurnAngle(actor, &actor->pos, actor->move_yaw, 0x1000, &right_yaw);
        left_ok = G10_NavProbeTurnAngle(actor, &actor->pos, actor->move_yaw, -0x1000, &left_yaw);
        if (right_ok == 1 && !left_ok)
            actor->move_yaw = right_yaw;
        else if (!right_ok && left_ok == 1)
            actor->move_yaw = left_yaw;
        else {
            right_ok = G10_NavProbeTurnAngle(actor, &actor->pos, actor->move_yaw, 0x2000, &right_yaw);
            left_ok = G10_NavProbeTurnAngle(actor, &actor->pos, actor->move_yaw, -0x2000, &left_yaw);
            if (right_ok == 1 && !left_ok)
                actor->move_yaw = right_yaw;
            else if (!right_ok && left_ok == 1)
                actor->move_yaw = left_yaw;
            else {
                right_ok = G10_NavProbeTurnAngle(actor, &actor->pos, actor->move_yaw, 0x2000, &right_yaw);
                left_ok = G10_NavProbeTurnAngle(actor, &actor->pos, actor->move_yaw, -0x2000, &left_yaw);
                if (right_ok == 1 && !left_ok)
                    actor->move_yaw = right_yaw;
                else if (!right_ok && left_ok == 1)
                    actor->move_yaw = left_yaw;
                else
                    can_move = 0;
            }
        }
    }
    actor->forward_speed = 0;
    actor->push_x = 0;
    actor->push_y = 0;
    actor->push_x = 0;
    return can_move;
}
