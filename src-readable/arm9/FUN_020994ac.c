// FUN_020994ac - readable. matched: src/arm9/FUN_020994ac.c
/* Construct the NPC database: allocate its sub-heap, open its ZARC archive, decode tables 0/3/4, and build indices. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

G8NpcDatabase *NpcDatabase_Ctor(G8NpcDatabase *db)
{
    db->heap = 0;
    db->raw_0 = 0;
    db->tbl_0 = 0;
    db->raw_3 = 0;
    db->tbl_3 = 0;
    db->raw_4 = 0;
    db->tbl_4 = 0;
    db->field_1c = 0;
    db->field_20 = 0;
    db->story_rank = 1;
    crt_clear(G8_AS_U8_PTR(db->extra_buf), sizeof(db->extra_buf));
    db->field_3c = 0;
    db->field_40 = 0;
    db->field_44 = 0;
    void *sub_heap = psz_new(0x20);
    if (sub_heap)
        sub_heap = G8SubHeap_Init(sub_heap, 0x2800);
    db->heap = sub_heap;
    G8ZarcArchiveObj *zarc = G8_AS_ZARC_OBJ(psz_new(G8_ZARC_OBJ_SIZE));
    if (zarc)
        zarc = G8_AS_ZARC_OBJ(ZARC_Open(zarc, g_G8NpcDbConfig.zarc_path));
    if (G8SaveMgr_HasLoadedProfile(G8ActionMgr_Get()))
        db->story_rank = G8_PROFILE_STORY_RANK(G8ActionMgr_GetLocalSlot(G8ActionMgr_Get()));
    G8NpcDb_LoadRankTables(db, zarc, db->story_rank);
    s32 entry_sz = ZARC_GetEntrySize(zarc, 0);
    if (entry_sz > 0) {
        db->raw_0 = G8SubHeap_AllocAligned(db->heap, entry_sz, 0x10);
        G8_ZARC_READ_SYNC(zarc, 0, db->raw_0);
        db->tbl_0 = G8RelTable_Decode(db->raw_0);
    }
    entry_sz = ZARC_GetEntrySize(zarc, 3);
    if (entry_sz > 0) {
        db->raw_3 = G8SubHeap_AllocAligned(db->heap, entry_sz, 0x10);
        G8_ZARC_READ_SYNC(zarc, 3, db->raw_3);
        db->tbl_3 = G8RelTable_Decode(db->raw_3);
    }
    entry_sz = ZARC_GetEntrySize(zarc, 4);
    if (entry_sz > 0) {
        db->raw_4 = G8SubHeap_AllocAligned(db->heap, entry_sz, 0x10);
        G8_ZARC_READ_SYNC(zarc, 4, db->raw_4);
        db->tbl_4 = G8RelTable_Decode(db->raw_4);
    }
    if (zarc)
        delete zarc;
    G8NpcDb_BuildIndex(db, db->story_rank);
    G8NpcDb_Finalize(db);
    return db;
}

#ifdef __cplusplus
}
#endif
