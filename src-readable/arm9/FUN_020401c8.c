// FUN_020401c8 - readable. matched: src/arm9/FUN_020401c8.c
/* Search one of two stage event tables for an 8-byte key match and return the matching record. */
#include <psz_stage_v5.h>

EventKeyRecordV5 *StageEvent_FindKeyedRecordV5(EventTableHolderV5 *holder, const u8 *target_key, s32 table_idx)
{
    if (table_idx >= 0 && table_idx < EVENT_TBL_COUNT) {
        EventTableHeaderV5 *hdr = holder->root->tables[table_idx].hdr;
        EventKeyRecordV5 *rec = hdr->records;
        s32 rec_count = hdr->count;
        s32 entry_idx = 0;
        while (entry_idx < rec_count) {
            if (crt_memcmp(rec->key, target_key, EVENT_KEY_LEN) == 0)
                return rec;
            entry_idx++;
            rec++;
        }
    }
    return 0;
}
