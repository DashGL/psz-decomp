// FUN_0206e580 - readable. matched: src/arm9/FUN_0206e580.c
/* Restore the base vtable and unlink a SceneRenderObj from both render lists. */
#include <psz_field_ai.h>

extern SceneRenderObjVtable g_SceneRenderObjVtable[];

SceneRenderObj *SceneRenderObj_Dtor(SceneRenderObj *obj)
{
    obj->vtable = g_SceneRenderObjVtable;
    SceneRenderObj_UnlinkPrimary(obj);
    SceneRenderObj_UnlinkSecondary(obj);
    return obj;
}
