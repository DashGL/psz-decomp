// FUN_0206e740 - readable. matched: src/arm9/FUN_0206e740.c
/* Set the post-draw callback user argument on a SceneRenderObj. */
#include <psz_field_ai.h>

void SceneRenderObj_SetPostDrawArg(SceneRenderObj *obj, u32 user_arg)
{
    obj->post_draw_arg = user_arg;
}
