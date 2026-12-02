// FUN_0206e454 - readable. matched: src/arm9/FUN_0206e454.c
/* Submit an indexed model render object's transform, callbacks, and draw call if active. */
#include <psz_gameplay_v5.h>

void ModelRenderObj_DrawWithCallbacks(ModelRenderObj *obj)
{
    if (obj->resource && (obj->flags & RENDER_MODEL_FLAG_ACTIVE)) {
        Gfx_SetPosition(&obj->pos);
        MI_Copy36B(&obj->rot_mtx, g_GfxIdentityMtx);
        g_GfxRenderState.render_flags &= ~GFX_RENDER_FLAG_CLEAR_MASK;
        Gfx_SetScale(&obj->scale);
        Gfx_FlushRenderState();
        if (obj->pre_draw_cb)
            obj->pre_draw_cb(obj->pre_draw_ctx);
        Gfx_DrawIndexedModel(obj->resource, obj->draw_param_a, obj->draw_param_b, 1);
        if (obj->post_draw_cb)
            obj->post_draw_cb(obj->post_draw_ctx);
    }
}
