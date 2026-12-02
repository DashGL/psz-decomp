// FUN_0209e03c - readable. matched: src/arm9/FUN_0209e03c.c
/* Virtually destroy the optional secondary object owned by TextTableMgr and reset active_id to 65535. */
#include <psz_net_ext.h>

void TextTableMgr_ReleaseSecondary(TextTableMgrExt *mgr)
{
    DeletingObj *child_obj = mgr->secondary_obj;

    if (child_obj) {
        if (child_obj)
            child_obj->vtable->deleting_dtor(child_obj);
        mgr->secondary_obj = 0;
    }
    mgr->active_id = TEXT_TABLE_SENTINEL;
}
