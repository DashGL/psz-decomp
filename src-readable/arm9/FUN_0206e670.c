// FUN_0206e670 - readable. matched: src/arm9/FUN_0206e670.c
/* Unlink a SceneRenderObj from its primary doubly-linked render chain. */
#include <psz_field_ai.h>

extern void *g_ResMgrInstance;

void SceneRenderObj_UnlinkPrimary(SceneRenderObj *obj)
{
    SceneRenderObj *prev_obj = obj->primary_prev;

    if (prev_obj)
        prev_obj->primary_next = obj->primary_next;
    else {
        void *res_mgr = g_ResMgrInstance;

        if (res_mgr)
            ResMgr_GetModelSlotOrDummy(res_mgr, obj->slot_id)->primary_head = obj->primary_next;
    }
    if (obj->primary_next)
        obj->primary_next->primary_prev = obj->primary_prev;
}
