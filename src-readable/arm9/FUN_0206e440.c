// FUN_0206e440 - readable. matched: src/arm9/FUN_0206e440.c
/* Run the deleting destructor for an extended SceneRenderObj and free the object. */
#include <psz_field_ai.h>

SceneRenderObj *SceneRenderObj_DeleteEx(SceneRenderObj *obj)
{
    SceneRenderObj_BaseDtor(obj);
    psz_delete(obj);
    return obj;
}
