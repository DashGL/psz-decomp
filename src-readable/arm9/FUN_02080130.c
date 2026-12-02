// FUN_02080130 - readable. matched: src/arm9/FUN_02080130.c
/* Draw a field prop model and reset its one-shot render callback unless persistent bit 0 is set. */
#include <psz_gameplay_v5.h>

void FieldPropRender_Draw(FieldPropRenderObj *prop)
{
    FieldProp_SyncTransform(prop);
    Gfx_SetPosition(&prop->pos);
    MI_Copy36B(&prop->rot_mtx, g_GfxIdentityMtx);
    g_GfxRenderState.render_flags &= ~GFX_RENDER_FLAG_CLEAR_MASK;
    Gfx_SetScale(&prop->scale);
    Gfx_FlushRenderState();
    FieldProp_DrawDefault(prop);
    if (GP5_SELECT_ZERO(prop->render_mode_bits & 1)) {
        PropModelSlot *slot = prop->model_slot;

        slot->render_flags &= ~PROP_RENDER_FLAG_CALLBACK;
        PropModelSlot_SetDrawCb(slot, FieldProp_DrawDefault);
    }
}
