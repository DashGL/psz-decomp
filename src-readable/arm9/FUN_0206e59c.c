// FUN_0206e59c - readable. matched: src/arm9/FUN_0206e59c.c
/* Unlink a SceneRenderObj from both render lists and release its heap allocation. */
#include <psz_field_ai.h>

extern SceneRenderObjVtable g_SceneRenderObjVtable[];

SceneRenderObj *SceneRenderObj_Delete(SceneRenderObj *obj)
{
    obj->vtable = g_SceneRenderObjVtable;
    SceneRenderObj_UnlinkPrimary(obj);
    SceneRenderObj_UnlinkSecondary(obj);
    psz_delete(obj);
    return obj;
}
