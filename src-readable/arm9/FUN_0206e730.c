// FUN_0206e730 - readable. matched: src/arm9/FUN_0206e730.c
/* Set the post-draw callback pointer on a SceneRenderObj. */
#include <psz_field_ai.h>

void SceneRenderObj_SetPostDrawCb(SceneRenderObj *obj, u32 callback)
{
    obj->post_draw_cb = callback;
}
