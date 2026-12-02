// FUN_02050440 - readable. matched: src/arm9/FUN_02050440.c
/* Binary-search a StageObjectBank's sorted StageObjectRecord table by (type, subtype),
 * returning the entry index or STAGE_OBJ_INDEX_NONE (0xff) if absent. */
#include <psz_object.h>

u32 StageObjectBank_FindIndex(StageObjectBank *bank, int type, int subtype)
{
    if (type < 0 || type >= STAGE_OBJ_TYPE_LIMIT)
        return STAGE_OBJ_INDEX_NONE;
    if (subtype < 0)
        return STAGE_OBJ_INDEX_NONE;
    if (bank->prm_tbl) {
        StageObjectParamTable *tbl = bank->prm_tbl;
        u32 lo = 0;
        u32 hi = tbl->count - 1;
        StageObjectRecord *records = tbl->records;
        u32 utype = type;
        u32 usub = subtype;
        u32 key = (utype << 16) | usub;

        while (lo < hi) {
            u32 mid = (lo + hi) >> 1;
            if (StageObjectRecord_GetKey(&records[mid]) < key)
                lo = mid + 1;
            else
                hi = mid;
        }
        if (StageObjectRecord_GetKey(&records[lo]) == key)
            return lo & 0xff;
    }
    return STAGE_OBJ_INDEX_NONE;
}
