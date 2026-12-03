// FUN_02093634 - readable. matched: src/arm9/FUN_02093634.c
//
// Handles state-transition events (0..6) on a vertically sliding stage barrier:
// snaps height when paused, spawns impact debris on event 2, and starts
// upward/downward vertical velocity with matching positional sound effects.

#include "psz_game_v10.h"

void StageBarrier_OnEvent(G10StageBarrierObj *barrier, int event_id)
{
    VecFx32 out0, pos2, origin, scale, out3, sound3, sound4, sound5, out5, sound6, sound1;
    VecFx32 b0, a0, offset, b3, a3, b5, a5, pos0, pos3, pos5;
    G10GateDebrisDesc effect;
    int scale_x, scale_y, scale_z;
    u32 angle;

    if (event_id == 0) {
        pos0 = barrier->pos;
        a0 = pos0;
        b0 = pos0;
        vec3_set(&out0, b0.x, barrier->base_y - barrier->drop_height, a0.z);
        G10_StageObjSetPos(barrier, &out0);
    } else if (event_id == 2) {
        if (G10_StageIsPaused())
            return;
        pos2 = barrier->pos;
        G10_StagePlayPosSfx(4, 0, &pos2);
        G10_ProjDescInit(&effect);
        angle = G10_BarrierRandBound(G10_LcgStateDat, 0);
        scale_x = FX_Div(G10_BarrierRandBound(G10_LcgStateDat, 4095), 20480) + 5325;
        scale_y = FX_Div(G10_BarrierRandBound(G10_LcgStateDat, 4095), 20480) + 5325;
        scale_z = FX_Div(G10_BarrierRandBound(G10_LcgStateDat, 4095), 20480) + 5325;
        effect.effect_id = 40;
        origin = barrier->pos;
        offset.x = 0;
        offset.y = 4915;
        offset.z = 0;
        G10_Vec3AddInPlace(&origin, &offset);
        effect.pos = origin;
        scale.x = scale_x;
        scale.y = scale_y;
        scale.z = scale_z;
        effect.scale = scale;
        effect.rot[2] = angle;
        G10_ProjSpawnObject(&effect, 0, 0);
        G10_StageTrapUpdateBeam(barrier->beam_ctrl);
    } else if (event_id == 3) {
        if (G10_StageIsPaused()) {
            barrier->move_state = 2;
            pos3 = barrier->pos;
            a3 = pos3;
            b3 = pos3;
            vec3_set(&out3, b3.x, barrier->base_y, a3.z);
            G10_StageObjSetPos(barrier, &out3);
        } else {
            sound3 = barrier->pos;
            G10_StagePlayPosSfx(4, 4, &sound3);
            barrier->move_state = 1;
            barrier->move_vel_y = 410;
        }
    } else if (event_id == 4) {
        if (G10_StageIsPaused())
            barrier->move_state = 2;
        else {
            sound4 = barrier->pos;
            G10_StagePlayPosSfx(4, 5, &sound4);
            barrier->move_state = 1;
            barrier->move_vel_y = -410;
        }
    } else if (event_id == 5) {
        if (!G10_StageIsPaused()) {
            sound5 = barrier->pos;
            G10_StagePlayPosSfx(4, 5, &sound5);
            barrier->move_state = 1;
            barrier->move_vel_y = -410;
        } else {
            barrier->move_state = 0;
            pos5 = barrier->pos;
            a5 = pos5;
            b5 = pos5;
            vec3_set(&out5, b5.x, barrier->base_y - barrier->drop_height, a5.z);
            G10_StageObjSetPos(barrier, &out5);
        }
    } else if (event_id == 6) {
        barrier->flag_84 = 0;
        if (!G10_StageIsPaused()) {
            sound6 = barrier->pos;
            G10_StagePlayPosSfx(4, 4, &sound6);
            barrier->move_state = 1;
            barrier->move_vel_y = 410;
        }
    } else if (event_id == 1) {
        if (!G10_StageIsPaused()) {
            sound1 = barrier->pos;
            G10_StagePlayPosSfx(4, 12, &sound1);
        }
    }
}
