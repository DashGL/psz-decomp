// FUN_0206e728 - readable. matched: src/arm9/FUN_0206e728.c
/* Set the pre-draw callback pointer on a SceneRenderObj. */
#include <psz_field_ai.h>

void SceneRenderObj_SetPreDrawCb(SceneRenderObj *obj, u32 callback)
{
    obj->pre_draw_cb = callback;
}
