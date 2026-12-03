// FUN_0209d7c8 - readable. matched: src/arm9/FUN_0209d7c8.c
/* Construct a stage pillar/switch prop, bind both vtables, initialize its sub-body and helpers, and mirror its flag bit. */
#include "psz_game_v8.h"

G8PillarPropObj *PillarProp_Ctor(G8PillarPropObj *prop, void *param_ptr)
{
    G8PillarSpawnParams spawn_params;
    VecFx32 zero_vec;
    VecFx32 init_pos;
    G8StageObj_BaseCtor(prop, param_ptr, 19);
    G8Pillar_InitSubBase(&prop->vtable_secondary, G8StageObj_GetGroupId(prop));
    prop->vtable_primary = g_G8PillarVtablePrimary;
    prop->vtable_secondary = g_G8PillarVtableSecondary;
    prop->meta = *prop->meta_ptr;
    prop->flag_ptr = G8StageObj_GetOwnerHandle(prop);
    {
        VecFx32 param_pos;
        int yaw_val = prop->yaw;
        int grp_id;
        init_pos = prop->pos;
        G8PillarBody_Init(prop->sub_body, &init_pos, G8_AS_U16(yaw_val));
        prop->state_128 = 0;
        G8StageHelper_Init(prop->helper_a, prop->meta->part_a, 1, 1);
        G8StageHelper_Init(prop->helper_b, prop->meta->part_b, 1, 0);
        prop->prop_flags = 0;
        prop->state_140 = 0;
        yaw_val = prop->yaw;
        param_pos = prop->pos;
        grp_id = G8StageObj_GetGroupId(prop);
        G8PillarParams_Init(&spawn_params, &param_pos, yaw_val, grp_id, 21, 4);
        spawn_params.words[6] = 22;
        spawn_params.angle = 0x5555;
        G8PillarBody_ApplyParams(prop->sub_body, spawn_params);
        G8Pillar_SetSubParam(&prop->vtable_secondary, prop->meta->prop_param);
        zero_vec.x = 0;
        zero_vec.y = 0;
        zero_vec.z = 0;
        G8PillarBody_SetOffset(prop->sub_body, &zero_vec, 0);
        G8PillarBody_BindGroup(prop->sub_body, G8StageObj_GetGroupId(prop));
        prop->state_3c = 0;
        prop->state_3e = 22;
        if (G8_SELECT_NZ(*prop->flag_ptr & 1))
            prop->prop_flags |= 1;
    }
    return prop;
}
