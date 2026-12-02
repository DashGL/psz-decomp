// FUN_0206e40c - readable. matched: src/arm9/FUN_0206e40c.c
/* Construct an extended SceneRenderObj, install its vtable, and store extra parameters. */
#include <psz_field_ai.h>

extern SceneRenderObjVtable g_SceneRenderObjExVtable[];

SceneRenderObj *SceneRenderObj_CreateEx(SceneRenderObj *obj, u32 resource, u32 arg_b, u32 slot_id, u32 layer_id, u32 param_a, u32 param_b)
{
    SceneRenderObj_Ctor(obj, resource, arg_b, slot_id, layer_id);
    obj->vtable = g_SceneRenderObjExVtable;
    obj->ex_param_a = param_a;
    obj->ex_param_b = param_b;
    return obj;
}
