// FUN_020b7a34 - readable. matched: src/arm9/FUN_020b7a34.c
/* Detach a stage effect from the global manager, restore saved mode, and free its buffer. */
#include <psz_engine_v4.h>

void StageEffectObj_Release(StageEffectObj *obj)
{
    StageEffectMgr *mgr = g_StageEffectMgr;

    if (mgr) {
        void *fx_handle = obj->handle;

        if (fx_handle) {
            StageEffectMgr_DetachHandle(mgr, fx_handle);
            StageEffectMgr_FreeId(mgr, obj->effect_id);
        }
        if (obj->saved_mode != STAGE_EFFECT_MODE_NONE) {
            mgr->active_mode = obj->saved_mode;
            obj->saved_mode = STAGE_EFFECT_MODE_NONE;
        }
    }
    if (obj->alloc_buf) {
        psz_delete_array(obj->alloc_buf);
        obj->alloc_buf = 0;
    }
}
