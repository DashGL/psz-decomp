// FUN_02099920 - readable. matched: src/arm9/FUN_02099920.c
/* Rebuild the five 16-byte tagged NPC ally name records from the localized ally name manager. */
#include <psz_ui_v7.h>

void NpcDataStore_RebuildNames(NpcDataStoreRaw *store)
{
    u8 tag_buf[NPC_NAME_RECORD_SIZE];
    u32 name_mgr;

    NpcDataStore_FreeBuf(store, store->name_table_ptr);
    store->name_table_ptr = HeapObj_AllocAligned(store->allocator, NPC_NAME_BUF_SIZE, NPC_NAME_RECORD_SIZE);
    name_mgr = AllyNameMgr_GetInstance();
    if (name_mgr) {
        u32 idx;
        for (idx = 0; idx < NPC_NAME_RECORD_COUNT; idx++) {
            u32 name_src = AllyNameMgr_LookupName(name_mgr, ActionPalette_GetLangId(ActionPalette_GetMgr()), 0, idx);
            if (name_src) {
                TaggedStr_InitFromPtr(tag_buf, name_src);
                TaggedStr_CopyToPtr(store->name_table_ptr + idx * NPC_NAME_RECORD_SIZE, tag_buf);
            }
        }
    }
}
