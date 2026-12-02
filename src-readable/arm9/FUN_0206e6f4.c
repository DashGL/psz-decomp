// FUN_0206e6f4 - readable. matched: src/arm9/FUN_0206e6f4.c
/* Unlink a SceneRenderObj from its secondary doubly-linked render layer chain. */
#include <psz_field_ai.h>

extern void *g_ResMgrInstance;

void SceneRenderObj_UnlinkSecondary(SceneRenderObj *obj)
{
    SceneRenderObj *prev_obj = obj->secondary_prev;

    if (prev_obj)
        prev_obj->secondary_next = obj->secondary_next;
    else {
        void *res_mgr = g_ResMgrInstance;

        if (res_mgr)
            ResMgr_RemoveSecondaryNode(res_mgr, obj, obj->layer_id);
    }
    if (obj->secondary_next)
        obj->secondary_next->secondary_prev = obj->secondary_prev;
}
