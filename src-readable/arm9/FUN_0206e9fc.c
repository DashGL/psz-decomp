// FUN_0206e9fc - readable. matched: src/arm9/FUN_0206e9fc.c
/* Construct a LevelDataMgr, initialize its four string-pair class slots, and clear table. */
#include <psz_field_ai.h>

extern LevelDataMgrVtable g_LevelDataMgrVtable[];

LevelDataMgr *LevelDataMgr_Ctor(LevelDataMgr *mgr)
{
    LevelClassSlot *slot;
    LevelClassSlot *end_slot;

    mgr->vtable = g_LevelDataMgrVtable;
    slot = mgr->slots;
    end_slot = mgr->slots + LEVEL_MGR_SLOT_COUNT;
    do {
        PSZ_Str16_Init(slot->str_a);
        PSZ_Str16_Init(slot->str_b);
        slot++;
    } while (slot < end_slot);
    mgr->table.data = 0;
    mgr->table.entry_ptr = 0;
    return mgr;
}
