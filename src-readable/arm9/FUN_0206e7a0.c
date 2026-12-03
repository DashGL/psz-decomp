// FUN_0206e7a0 - readable. matched: src/arm9/FUN_0206e7a0.c
/* Open the stage ZARC archive, load and decode the descriptor's primary entry plus metadata entry 14, and close it. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

int StageDataMgr_LoadFromZarc(const s8 *desc)
{
    if (g_G8StageDataMgr) {
        int entry_idx = G8StageDesc_ToEntryIndex(desc);
        G8ZarcArchiveObj *zarc;
        void *raw_buf, *decoded_tbl;
        s32 entry_size;
        if (g_G8StageDataMgr->decoded_data)
            G8StageData_ReleaseSlot(&g_G8StageDataMgr->raw_buf);
        zarc = G8_AS_ZARC_OBJ(psz_new(G8_ZARC_OBJ_SIZE));
        if (zarc)
            zarc = G8_AS_ZARC_OBJ(ZARC_Open(zarc, g_G8StageDataZarcPath));
        entry_size = ZARC_GetEntrySize(zarc, entry_idx);
        if (entry_size > 0) {
            raw_buf = G8Mem_AllocAligned(G8_AS_U32(entry_size), G8_ZARC_DATA_ALIGN);
            G8_ZARC_READ_SYNC(zarc, entry_idx, raw_buf);
            g_G8StageDataMgr->raw_buf = raw_buf;
            decoded_tbl = G8RelTable_Decode(raw_buf);
            g_G8StageDataMgr->decoded_data = decoded_tbl;
        }
        entry_size = ZARC_GetEntrySize(zarc, G8_ZARC_META_ENTRY_INDEX);
        if (entry_size > 0) {
            raw_buf = G8Mem_AllocAligned(G8_AS_U32(entry_size), G8_ZARC_DATA_ALIGN);
            G8_ZARC_READ_SYNC(zarc, G8_ZARC_META_ENTRY_INDEX, raw_buf);
            decoded_tbl = G8RelTable_Decode(raw_buf);
            G8StageData_CopyMeta(g_G8StageDataMgr->meta_record, G8_ZARC_META_ENTRY(decoded_tbl, entry_idx));
            if (raw_buf)
                psz_delete_array(raw_buf);
        }
        if (zarc)
            delete zarc;
        return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
