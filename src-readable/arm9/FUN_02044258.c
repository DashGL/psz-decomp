// FUN_02044258 - readable. matched: src/arm9/FUN_02044258.c
/* Release every collider handle in owner->colliders and free the collider array. */
#include <psz_model3d.h>

void ColliderList_ReleaseAll(ModelPartOwner *owner)
{
    if (owner->colliders) {
        s32 col_idx;

        for (col_idx = 0; col_idx < owner->collider_count; col_idx++) {
            void *col_mgr = ColliderMgr_GetInstance();

            ColliderMgr_ReleaseHandle(col_mgr, owner->colliders[col_idx].handle);
        }
        psz_delete_buf(owner->colliders);
        owner->colliders = 0;
    }
}
