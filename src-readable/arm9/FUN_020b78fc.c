// FUN_020b78fc - readable. matched: src/arm9/FUN_020b78fc.c
/* Construct a stage effect object with its vtable and default sentinel fields. */
#include <psz_engine_v4.h>

StageEffectObj *StageEffectObj_Ctor(StageEffectObj *obj)
{
    StageObjBase_Ctor(obj);
    obj->vtbl = ENG4_VTBL_PTR(g_StageEffectObjVtbl);
    obj->alloc_buf = 0;
    obj->effect_id = STAGE_EFFECT_ID_NONE;
    obj->handle = 0;
    obj->saved_mode = STAGE_EFFECT_MODE_NONE;
    return obj;
}
