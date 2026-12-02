// FUN_02076c60 - readable. matched: src/arm9/FUN_02076c60.c
/* Construct a field prop object, apply its bounds, and start its optional indexed animation. */
#include <psz_gameplay_v5.h>

FieldPropObj *FieldPropObj_Ctor(FieldPropObj *prop, void *src_desc)
{
    s8 anim_lut[10];
    VecFx32 bounds;
    s32 anim_idx;

    FieldProp_InitBase(prop, src_desc, 5);
    FieldPropSub_Init(&prop->sub_vtable, FieldProp_GetOwner(prop), 0);
    prop->vtable = g_FieldPropVtable;
    prop->sub_vtable = g_FieldPropSubVtable;
    prop->init_cfg = prop->desc_slot->cfg;
    prop->state_word = 0;
    FieldProp_BuildBounds(&bounds, prop->init_cfg->cfg_id);
    FieldProp_SetBounds(prop, &bounds);
    anim_idx = prop->init_cfg->anim_idx;
    if (anim_idx >= 0 && anim_idx < 10) {
        GP5_COPY_BYTES10(anim_lut, g_FieldPropAnimTable);
        FieldPropSub_PlayAnim(&prop->sub_vtable, 0, anim_lut[anim_idx]);
    }
    return prop;
}
