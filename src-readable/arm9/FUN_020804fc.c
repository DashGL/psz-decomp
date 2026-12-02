// FUN_020804fc - readable. matched: src/arm9/FUN_020804fc.c
/* Update a field prop's base state, bind its draw callback on activation, or sync transforms. */
#include <psz_gameplay_v5.h>

s32 FieldPropRender_Update(FieldPropRenderObj *prop)
{
    s32 base_status = FieldProp_UpdateBase(prop);

    if (!base_status) {
        PropModelSlot *slot = prop->model_slot;

        if (slot) {
            if (!GP5_ENUM_BOOL((prop->state_flags & PROP_RENDER_FLAG_ACTIVE) == 0)) {
                prop->state_flags &= ~PROP_RENDER_FLAG_ACTIVE;
                slot->render_flags |= PROP_RENDER_FLAG_ACTIVE;
                slot->render_flags |= PROP_RENDER_FLAG_CALLBACK;
                if (prop->prop_type == PROP_RENDER_SPECIAL_TYPE)
                    PropModelSlot_SetDrawCb(slot, FieldProp_DrawSpecial);
                else
                    PropModelSlot_SetDrawCb(slot, FieldProp_DrawNormal);
            } else if (!GP5_ENUM_BOOL(prop->render_mode_bits & 1))
                FieldProp_SyncTransform(prop);
        }
    }
    return base_status;
}
