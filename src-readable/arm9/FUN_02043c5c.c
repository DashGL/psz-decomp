// FUN_02043c5c - readable. matched: src/arm9/FUN_02043c5c.c
/* Destroy every sub-part model via ResMgr and free the owner parts array. */
#include <psz_model3d.h>

void ModelPartList_ReleaseAll(ModelPartOwner *owner)
{
    if (owner->parts) {
        void *res_mgr = g_ResMgr;
        s32 part_idx;

        for (part_idx = 0; part_idx < owner->part_count; part_idx++)
            ResMgr_DestroyModel(res_mgr, owner->parts[part_idx].model);
        psz_delete_buf(owner->parts);
        owner->parts = 0;
    }
}
