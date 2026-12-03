// FUN_02083ad4 - readable. matched: src/arm9/FUN_02083ad4.c
/* Snapshot the current boss camera eye/look vectors and compute its rotated intro orbit eye and look targets. */
#include "psz_game_v8.h"

void BossCam_ComputeIntroPose(G8BossIntroCam *cam)
{
    G8BossIntroOut *out_pose = &cam->out;
    G8BossCamTargetActor *boss_actor;
    VecFx32 *boss_pos;
    VecFx32 ply_pos, to_ply;
    out_pose->lerp_timer = g_G8MaxDistance_Unk;
    {
        MtxFx33 rot_mtx;
        VecFx32 eye_off, look_off, forward_off;
        VecFx32 saved_eye, saved_look, final_look;
        int yaw_angle, trig_idx;
        vec3_copy(&saved_eye, &cam->cur_eye);
        out_pose->start_eye = saved_eye;
        vec3_copy(&saved_look, &cam->cur_look);
        out_pose->start_look = saved_look;
        boss_actor = G8BossCam_GetTarget(cam);
        boss_pos = &boss_actor->pos;
        if (g_G8LocalPlayerPos) {
            vec3_copy(&ply_pos, &g_G8LocalPlayerPos->pos);
            G8Vec3_Sub(&to_ply, &ply_pos, boss_pos);
            G8Vec3_NormalizeInPlace(&to_ply);
            yaw_angle = G8Math_Acos(to_ply.z);
            if (to_ply.x < 0)
                yaw_angle = G8_AS_U16(G8_ANGLE_FULL_TURN - yaw_angle);
        } else
            yaw_angle = 0;
        trig_idx = (yaw_angle >> 4) * 2;
        G8Mtx33_FromAngles(&rot_mtx, g_G8TrigTable[trig_idx], g_G8TrigTable[trig_idx + 1]);
        eye_off.x = 0;
        eye_off.y = 7168;
        eye_off.z = 49152;
        look_off.x = 0;
        look_off.y = 12288;
        look_off.z = 0;
        MTX_MultVec33(&eye_off, &rot_mtx, &eye_off);
        MTX_MultVec33(&look_off, &rot_mtx, &look_off);
        G8Vec3_AddInPlace(&eye_off, boss_pos);
        G8Vec3_AddInPlace(&look_off, boss_pos);
        trig_idx = (boss_actor->yaw >> 4) * 2;
        forward_off.x = g_G8TrigTable[trig_idx];
        forward_off.y = 0;
        forward_off.z = g_G8TrigTable[trig_idx + 1];
        G8Vec3_ScaleFixed(&forward_off, 12288);
        out_pose->end_eye = eye_off;
        G8Vec3_Add(&final_look, &look_off, &forward_off);
        out_pose->end_look = final_look;
    }
}
