// FUN_02072a40 - readable. matched: src/arm9/FUN_02072a40.c
/* Find the nth network record matching a secondary key, or return null if fewer exist. */
#include <psz_gameplay_v3.h>

NetRecord *NetRecordTable_FindNthByKey(NetRecordTable *table, u32 key_id, s32 target_match)
{
    s32 matched = 0;
    s32 idx;
    for (idx = 0; idx < table->capacity; idx++) {
        NetRecord *rec = Gp3_NetRecordTableGet(table, idx);
        if (rec->secondary_id == key_id) {
            if (matched == target_match)
                return rec;
            matched++;
        }
    }
    return 0;
}
