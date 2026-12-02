// FUN_0206e738 - readable. matched: src/arm9/FUN_0206e738.c
/* Set the pre-draw callback user argument on a SceneRenderObj. */
#include <psz_field_ai.h>

void SceneRenderObj_SetPreDrawArg(SceneRenderObj *obj, u32 user_arg)
{
    obj->pre_draw_arg = user_arg;
}
