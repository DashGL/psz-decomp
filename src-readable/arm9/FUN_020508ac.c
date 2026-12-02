// FUN_020508ac - readable. matched: src/arm9/FUN_020508ac.c
/* Resolve a StageObjectRef to its 36-byte StageObjectRecord (bank 2 aliases bank 0). */
#include <psz_object.h>

enum ObjRefState {
    OBJ_REF_INVALID = 0,
    OBJ_REF_VALID   = 1
};

StageObjectRecord *StageObjectManager_GetRecord(StageObjectManager *mgr, const StageObjectRef *ref)
{
    int valid = (ref->status == 1) ? OBJ_REF_VALID : OBJ_REF_INVALID;

    if (valid) {
        int bank_idx = ref->bank_idx;
        if (bank_idx == 2)
            return StageObjectBank_GetRecord(&mgr->banks[0], ref->entry_idx);
        if (bank_idx >= 0 && bank_idx < STAGE_OBJ_BANK_COUNT)
            return StageObjectBank_GetRecord(&mgr->banks[bank_idx], ref->entry_idx);
        return 0;
    }
    return 0;
}
