// FUN_0206e5d8 - readable. matched: src/arm9/FUN_0206e5d8.c
/* Submit a mesh render object's transform, pre/post callbacks, and mesh draw call if active. */
#include <psz_gameplay_v5.h>

void ModelRenderObj_DrawMesh(ModelRenderObj *obj)
{
    if (obj->resource && (obj->flags & RENDER_MODEL_FLAG_ACTIVE)) {
        Gfx_SetPosition(&obj->pos);
        MI_Copy36B(&obj->rot_mtx, g_GfxIdentityMtx);
        g_GfxRenderState.render_flags &= ~GFX_RENDER_FLAG_CLEAR_MASK;
        Gfx_SetScale(&obj->scale);
        Gfx_FlushRenderState();
        if (obj->pre_draw_cb)
            obj->pre_draw_cb(obj->pre_draw_ctx);
        Gfx_DrawMesh(obj->mesh_data);
        if (obj->post_draw_cb)
            obj->post_draw_cb(obj->post_draw_ctx);
    }
}
