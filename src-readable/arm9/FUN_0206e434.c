// FUN_0206e434 - readable. matched: src/arm9/FUN_0206e434.c
/* Run the non-deleting destructor for an extended SceneRenderObj and return self. */
#include <psz_field_ai.h>

SceneRenderObj *SceneRenderObj_DestroyEx(SceneRenderObj *obj)
{
    SceneRenderObj_BaseDtor(obj);
    return obj;
}
