// FUN_020bef44 - readable. matched: src/arm9/FUN_020bef44.c
/* Allocate a new collision handle, bind it to payload, activate its slot, and return the handle. */
#include <psz_engine_ext.h>

u32 ColTable_BindPayload(ColSlot *col_table, ColPayload *rec)
{
    u32 new_handle = ColTable_AllocHandle(col_table);

    if (new_handle != COL_HANDLE_INVALID) {
        ColSlot *slot = ColTable_LookupSlot(col_table, new_handle);

        if (slot) {
            slot->payload = rec;
            rec->handle = new_handle;
            ColTable_ActivateSlot(col_table, slot);
        }
    }
    return new_handle;
}
