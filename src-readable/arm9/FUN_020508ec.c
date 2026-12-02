// FUN_020508ec - readable. matched: src/arm9/FUN_020508ec.c
/* Resolve a StageObjectRef to its 14-byte StageObjectResHandles (bank 2 indexes extra_handles). */
#include <psz_object.h>

enum ObjRefState {
    OBJ_REF_INVALID = 0,
    OBJ_REF_VALID   = 1
};

StageObjectResHandles *StageObjectManager_GetHandles(StageObjectManager *mgr, const StageObjectRef *ref)
{
    if ((ref->status == 1) ? OBJ_REF_VALID : OBJ_REF_INVALID) {
        int bank_idx = ref->bank_idx;
        if (bank_idx >= 0 && bank_idx < STAGE_OBJ_BANK_COUNT) {
            if (bank_idx == 2) {
                StageObjectRecord *rec = StageObjectBank_GetRecord(&mgr->banks[0], ref->entry_idx);
                return &mgr->extra_handles[rec->subtype];
            }
            return StageObjectBank_GetHandles(&mgr->banks[bank_idx], ref->entry_idx);
        }
    }
    return 0;
}
