// FUN_02050948 - readable. matched: src/arm9/FUN_02050948.c
/* Search all 3 StageObjectBanks for (type, subtype) and write the resolved StageObjectRef. */
#include <psz_object.h>

void StageObjectManager_ResolveRef(StageObjectRef *out_ref, StageObjectManager *mgr, int type, int subtype)
{
    int i;

    if (type == 14)
        type = 0;
    out_ref->status = 0;
    out_ref->bank_idx = -1;
    out_ref->entry_idx = 0;
    out_ref->status = 2;
    for (i = 0; i < STAGE_OBJ_BANK_COUNT; i++) {
        u32 idx = StageObjectBank_FindIndex(&mgr->banks[i], type, subtype);
        if (idx != STAGE_OBJ_INDEX_NONE) {
            out_ref->entry_idx = idx;
            out_ref->bank_idx = i;
            out_ref->status = 1;
            if (type == 19)
                out_ref->bank_idx = 2;
            return;
        }
    }
}
