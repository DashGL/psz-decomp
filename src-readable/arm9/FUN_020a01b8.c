// FUN_020a01b8 - readable. matched: src/arm9/FUN_020a01b8.c
/* Animate a stage floating/spinning object's sinusoidal vertical bob and decaying yaw rotation. */
#include <psz_ui_v7.h>

void StageSpinObj_Update(StageSpinObj *obj)
{
    VecFx32 orig_pos;
    s32 obj_mode = obj->mode;

    obj->cycle_frame++;
    if (obj->cycle_frame > STAGE_SPIN_CYCLE_FRAMES)
        obj->cycle_frame -= STAGE_SPIN_CYCLE_FRAMES;
    orig_pos = obj->position;
    if (!StageScene_IsAltMode()) {
        u16 yaw_step;

        if (obj_mode == 0) {
            VecFx32 idle_pos = obj->anchor_pos;
            s32 bob_y = UIV7_FX32_MUL_ROUND(g_SinCosFxTable[2 * ((STAGE_SPIN_ANGLE_STEP * (obj->cycle_frame % STAGE_SPIN_CYCLE_FRAMES)) >> 4)], STAGE_SPIN_BOB_AMP);
            bob_y += idle_pos.y;
            idle_pos.y = bob_y;
            FieldObj_SetPosition(obj, &idle_pos);
        } else if (obj_mode == 1 && orig_pos.y != obj->anchor_pos.y) {
            VecFx32 slow_pos = obj->anchor_pos;
            s32 bob_y = UIV7_FX32_MUL_ROUND(g_SinCosFxTable[2 * ((STAGE_SPIN_ANGLE_STEP * (obj->cycle_frame % STAGE_SPIN_CYCLE_FRAMES)) >> 4)], STAGE_SPIN_BOB_AMP);
            bob_y += slow_pos.y;
            slow_pos.y = bob_y;
            FieldObj_SetPosition(obj, &slow_pos);
        }
        yaw_step = obj->spin_speed;
        if (yaw_step) {
            u16 cur_yaw = obj->yaw;
            if (cur_yaw >= yaw_step)
                cur_yaw -= yaw_step;
            else
                cur_yaw = cur_yaw + 65536 - yaw_step;
            FieldObj_SetYaw(obj, cur_yaw);
            if (obj_mode == 1) {
                if (obj->spin_speed > STAGE_SPIN_YAW_DECAY)
                    obj->spin_speed -= STAGE_SPIN_YAW_DECAY;
                else
                    obj->spin_speed = 0;
            }
        }
    } else if (obj_mode == 1)
        obj->spin_speed = 0;
    FieldObj_UpdateBase(obj);
}
