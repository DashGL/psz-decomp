// FUN_020beeb0 - readable. matched: src/arm9/FUN_020beeb0.c
/* Return the payload pointer for an active collision handle that is populated and not pending free. */
#include <psz_engine_ext.h>

#ifdef __cplusplus
extern "C" {
#endif

void *ColTable_GetActivePayload(void *col_table, u32 handle)
{
    ColSlotCpp *slot = ColTable_LookupSlot(col_table, handle);

    if (slot) {
        void *rec = slot->payload;
        s32 is_empty = EXT_IS_ZERO(rec);

        if (!is_empty) {
            s32 is_pending = EXT_IS_NONZERO(slot->pending_free);

            if (!is_pending)
                return rec;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
