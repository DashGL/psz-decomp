// FUN_020bee7c - readable. matched: src/arm9/FUN_020bee7c.c
/* Return the payload pointer for a live collision handle that is populated and not pending free. */
#include <psz_engine_ext.h>

ColPayload *ColTable_GetLivePayload(ColSlot *col_table, u32 handle)
{
    ColSlot *slot = ColTable_LookupSlot(col_table, handle);
    s32 check_flag;

    if (slot) {
        check_flag = !EXT_VOLATILE_LOAD_PTR(slot);
        if (check_flag == 0) {
            check_flag = !!slot->pending_free;
            if (check_flag == 0)
                return slot->payload;
        }
    }
    return 0;
}
