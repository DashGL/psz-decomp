// FUN_02072a14 - readable. matched: src/arm9/FUN_02072a14.c
/* Find the first network record matching both primary and secondary IDs, or return null. */
#include <psz_gameplay_v3.h>

NetRecord *NetRecordTable_FindByPair(NetRecordTable *table, u32 primary_id, u32 secondary_id)
{
    s32 idx;
    for (idx = 0; idx < table->capacity; idx++) {
        NetRecord *rec = Gp3_NetRecordTableGet(table, idx);
        if (rec->primary_id == primary_id && rec->secondary_id == secondary_id)
            return rec;
    }
    return 0;
}
