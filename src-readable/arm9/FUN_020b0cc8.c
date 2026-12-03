// FUN_020b0cc8 - readable. matched: src/arm9/FUN_020b0cc8.c
/* Create and register a circular area collision trigger volume for a valid tier index (1..4). */
#include <psz_ui_v7.h>

void FieldObj_InitAreaTrigger(AreaTriggerObj *obj, s32 tier_num)
{
    s32 tier_idx = tier_num - 1;

    if (tier_idx >= 0 && tier_idx < AREA_TRIGGER_TIER_COUNT) {
        s32 radius_fx = g_AreaTriggerRadii[tier_idx];
        if (radius_fx) {
            s32 rad_in = radius_fx;
            UiV7PairFx trig_info;
            s32 inv_out;
            VecFx32 trig_params;

            obj->center_x = obj->origin_x;
            obj->center_z = obj->origin_z;
            obj->radius = radius_fx;
            Fixed_ComputeInv(&inv_out, &rad_in);
            obj->radius_sq_arg = rad_in;
            CollisionSphere_Set(&obj->sphere_kind, &obj->center_x, obj->radius);
            CollisionVolume_Reset(obj->vol_header);
            obj->copy_kind = obj->sphere_kind;
            obj->copy_data = obj->sphere_data;
            trig_params = g_AreaTriggerParams;
            trig_info.x = g_AreaTriggerInfoTable[10];
            trig_info.y = g_AreaTriggerInfoTable[11];
            obj->collision_handle = UIV7_AS_PTR(void, CollisionMgr_Register(CollisionMgr_GetInstance(), obj->vol_header, 1, &trig_params, &trig_info));
            CollisionMgr_SetActive(CollisionMgr_GetInstance(), UIV7_TO_S32(obj->collision_handle), 2);
        }
    }
}
