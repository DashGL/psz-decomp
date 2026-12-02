// FUN_0206e5bc - readable. matched: src/arm9/FUN_0206e5bc.c
/* Reset the base vtable and unlink a SceneRenderObj from primary and secondary chains. */
#include <psz_field_ai.h>

extern SceneRenderObjVtable g_SceneRenderObjVtable[];

SceneRenderObj *SceneRenderObj_BaseDtor(SceneRenderObj *obj)
{
    obj->vtable = g_SceneRenderObjVtable;
    SceneRenderObj_UnlinkPrimary(obj);
    SceneRenderObj_UnlinkSecondary(obj);
    return obj;
}
