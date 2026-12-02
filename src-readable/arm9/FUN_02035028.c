// FUN_02035028 - readable. matched: src/arm9/FUN_02035028.c
/* Construct the scene collider manager by zeroing headers and constructing all 11+2 collider slots. */
#include <psz_stage_col.h>

ColliderMgr *ColliderMgr_Ctor(ColliderMgr *col_mgr)
{
    ColliderEntry *entry_ptr;
    ColliderEntry *extra_ptr;

    col_mgr->state = 0;
    col_mgr->_unk08 = 0;
    col_mgr->_unk0c = 0;
    entry_ptr = col_mgr->entries;
    do {
        ColliderEntry_Ctor(entry_ptr);
        entry_ptr++;
    } while (entry_ptr < col_mgr->entries + COLLIDER_SLOT_COUNT);
    extra_ptr = col_mgr->extra;
    do {
        ColliderEntry_Ctor(extra_ptr);
        extra_ptr++;
    } while (extra_ptr < col_mgr->extra + COLLIDER_EXTRA_COUNT);
    return col_mgr;
}
