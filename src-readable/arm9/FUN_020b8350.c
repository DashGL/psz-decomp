// FUN_020b8350 - readable. matched: src/arm9/FUN_020b8350.c
/* Construct a StageObj39 object by initializing base kind 39 and setting its vtable. */
#include <psz_engine_v2.h>

StageObj39 *StageObj39_Ctor(StageObj39 *obj, void *init_arg)
{
    StageObjBase_Ctor(obj, init_arg, STAGE_OBJ39_KIND);
    obj->vtable = g_StageObj39Vtable;
    return obj;
}
