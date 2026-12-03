// FUN_0209b934 - readable. matched: src/arm9/FUN_0209b934.c
/* Configure a stage switch object's variant fields, mode, and model based on its setup kind and mode flag. */
#include "psz_game_v10.h"

void StageObj_ConfigureSwitchVariant(G10StageGateObj *obj)
{
    G10StageSetup24 setup;
    G10SwitchVariantParams initial, copy;
    int variant = 0, flags = 4, kind, obj_id;

    setup = G10_DEREF_STAGE_SETUP(obj);
    kind = G10_SETUP_KIND_BYTE(setup);
    if (!kind) {
        if (G10_CFG_MODE_BYTE(obj->cfg) == 1)
            variant = 2;
        else
            variant = 1;
        G10_StageSubSetParam(&obj->sub_vtable, 50);
        flags |= 8;
    } else if (kind == 1) {
        if (G10_CFG_MODE_BYTE(obj->cfg) == 1)
            variant = 4;
        else
            variant = 3;
        obj->variant_state = 0;
    } else if (kind == 2) {
        if (G10_CFG_MODE_BYTE(obj->cfg) == 1)
            variant = 6;
        else
            variant = 5;
        obj->variant_state = 3;
    } else if (kind == 3) {
        if (G10_CFG_MODE_BYTE(obj->cfg) == 1)
            variant = 8;
        else
            variant = 7;
        obj->variant_state = 1;
    }
    obj_id = G10_StageObjGetId(obj);
    initial.pos = obj->pos;
    initial.angle = obj->angle;
    initial.id = obj_id;
    initial.first_variant = variant;
    initial.second_variant = variant;
    initial.zero_1c = 0;
    initial.mode = 3;
    initial.zero_24 = 0;
    initial.flags = flags;
    initial.end_pad = 0;
    initial.mode = (G10_CFG_MODE_BYTE(obj->cfg) == 1) ? ((kind == 0) ? 1 : 2) : 3;
    copy = initial;
    obj->sw_pos = copy.pos;
    obj->sw_angle = copy.angle;
    obj->sw_id = copy.id;
    obj->sw_first = copy.first_variant;
    obj->sw_second = copy.second_variant;
    obj->sw_zero = copy.zero_1c;
    obj->sw_mode = copy.mode;
    obj->sw_zero2 = copy.zero_24;
    obj->sw_flags = copy.flags;
    obj->sw_end = copy.end_pad;
    if (!kind)
        G10_StageModelLoad(obj->model_ctrl, G10_SwitchModelKind0, 0);
    else
        G10_StageModelLoad(obj->model_ctrl, G10_SwitchModelOther, 0);
    G10_StageModelRegister(obj->model_ctrl, G10_StageObjGetId(obj));
}
