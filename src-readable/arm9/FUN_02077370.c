// FUN_02077370 - readable. matched: src/arm9/FUN_02077370.c
/* Construct a stage box/switch gimmick, bind both vtables, spawn its idle glow effect if unopened, and set motion. */
#include "psz_game_v8.h"

G8BoxGimmick *BoxGimmick_Ctor(G8BoxGimmick *box, void *param_ptr)
{
    G8FullEffectDesc fx_desc;
    VecFx32 lift_offset, fx_pos, base_pos, motion_vec;
    int box_kind;
    G8BoxFxFlags *fx_inst;
    G8StageObj_BaseCtor(box, param_ptr, 7);
    G8Box_InitSubBase(&box->vtable_secondary, G8StageObj_GetGroupId(box), 4);
    box->vtable_primary = g_G8BoxVtablePrimary;
    box->vtable_secondary = g_G8BoxVtableSecondary;
    box->config_ptr = G8_BOX_CONFIG_PTR(box);
    box->glow_fx = 0;
    G8Box_InitSubObj(box->sub_obj);
    box->state_64 = 0;
    G8EffectInitBuf_Reset(&fx_desc);
    lift_offset.x = 0;
    lift_offset.y = 205;
    lift_offset.z = 0;
    fx_desc.effect_kind = 5;
    G8StageObj_GetPos(&base_pos, box);
    G8Vec3_Add(&fx_pos, &base_pos, &lift_offset);
    fx_desc.pos = fx_pos;
    if (G8Box_IsAlreadyOpened(box)) {
        box->state_3c = 10;
        box->glow_fx = 0;
    } else {
        fx_inst = G8_AS_BOX_FX_FLAGS(G8Effect_SpawnFromInitBuf(&fx_desc, 0, 0));
        box->glow_fx = fx_inst;
        if (fx_inst)
            fx_inst->flags |= 1;
    }
    if (*box->config_ptr >= 0 || G8Box_IsAlreadyOpened(box)) {
        motion_vec.x = 0;
        motion_vec.y = FX32_ONE;
        motion_vec.z = 0;
        G8StageObj_SetMotion(box, &motion_vec);
    } else
        G8StageObj_StopMotion(box);
    box_kind = box->meta->box_type;
    if (box_kind >= 0 && box_kind < 22)
        G8Box_ConfigureParam(&box->vtable_secondary, 1, g_G8BoxTypeParamTable[box_kind]);
    return box;
}
