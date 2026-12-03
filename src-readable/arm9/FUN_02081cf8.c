// FUN_02081cf8 - readable. matched: src/arm9/FUN_02081cf8.c
/* Advance rotation angles across up to 20 field gimmick actors, applying deceleration for mode-5 entries. */
#include "psz_game_v8.h"

void RotGimmickCtrl_TickAngles(G8RotGimmickCtrl *ctrl)
{
    int stage_key, slot_idx, next_angle;
    u16 cur_angle, delta_angle, wrapped_angle;
    G8RotGimmickEntry *entry;
    G8RotGimmickActor *gimmick_actor;
    G8RotGimmickParam *param_arr;
    if (!G8_ENUM_BOOL(*ctrl->flags & G8_ROT_GIMMICK_FLAG_ACTIVE))
        return;
    G8StageKey_FromSession(&stage_key, g_G8ActiveSessionPtr->key_seed);
    for (slot_idx = 0; slot_idx < G8_ROT_GIMMICK_SLOTS; slot_idx++) {
        entry = G8StageObjReg_FindEntry(G8StageObjReg_GetInstance(), &stage_key, ctrl->base_idx - slot_idx);
        if (!entry || !entry->actor || entry->state == G8_ROT_ENTRY_STATE_DONE)
            continue;
        param_arr = ctrl->params;
        if (param_arr && slot_idx < ctrl->count && param_arr[slot_idx].mode == G8_ROT_DATA_MODE_DECAY) {
            if (ctrl->cur_speed[slot_idx] - ctrl->decel_step[slot_idx] > 0)
                ctrl->cur_speed[slot_idx] -= ctrl->decel_step[slot_idx];
            else
                ctrl->cur_speed[slot_idx] = 0;
        }
        gimmick_actor = entry->actor;
        cur_angle = G8_VOL_LOAD_U16(gimmick_actor->angle);
        delta_angle = ctrl->cur_speed[slot_idx];
        next_angle = cur_angle + delta_angle;
        if (next_angle > G8_ANGLE_FULL_TURN)
            wrapped_angle = G8_AS_U16(cur_angle + (delta_angle - G8_ANGLE_FULL_TURN));
        else
            wrapped_angle = G8_AS_U16(next_angle);
        gimmick_actor->angle = wrapped_angle;
        G8RotActor_ApplyTransform(gimmick_actor);
    }
}
