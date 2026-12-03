// FUN_020abe84 - readable. matched: src/arm9/FUN_020abe84.c
/* Disable player lock-on sensors while incapacitated, or update sensor cones, transforms, and aim slots. */
#include <psz_ui_v7.h>

void PlayerActor_UpdateLockSensors(PlayerLockSensorActor *actor)
{
    s32 slot_idx;
    s32 col_idx;
    s32 aim_mode;

    if (PlayerActor_IsIncapacitated(actor) || NpcActor_IsDisabled(actor)) {
        for (slot_idx = 0; slot_idx < PLAYER_LOCK_SENSOR_SLOTS; slot_idx++) {
            LockSensorPart *sensor = actor->sensors[slot_idx];
            if (sensor)
                sensor->flags |= 1;
        }
    } else {
        for (slot_idx = 0; slot_idx < PLAYER_LOCK_SENSOR_SLOTS; slot_idx++) {
            LockSensorPart *sensor = actor->sensors[slot_idx];
            if (sensor) {
                sensor->flags &= ~1;
                if (slot_idx < 3) {
                    aim_mode = ActionPalette_GetAimMode(ActionPalette_GetMgr());
                    if (UIV7_TO_U32(actor->combat_state - 9) <= 3 && UIV7_TO_U32(actor->mode_override) <= 1)
                        aim_mode = actor->mode_override;
                    LockSensor_Configure(actor->sensors[slot_idx], actor->range_tbl[aim_mode][slot_idx],
                                         actor->arc_tbl[aim_mode][slot_idx], actor->kind_tbl[aim_mode][slot_idx]);
                }
                LockSensor_SetTransform(actor->sensors[slot_idx], actor->world_pos, actor->yaw);
            }
        }
        for (slot_idx = 0; slot_idx < 2; slot_idx++) {
            for (col_idx = 0; col_idx < 3; col_idx++)
                PlayerActor_UpdateAimSlot(actor, slot_idx, col_idx);
        }
    }
}
