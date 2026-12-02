// FUN_02075068 - readable. matched: src/arm9/FUN_02075068.c
/* Look up a handle table entry, release its bound prop instance, and clear the slot. */
#include <psz_gameplay_v4.h>

void FieldHandleTable_ReleaseEntry(void *table, s32 handle)
{
    FieldHandleEntry *entry = Gp4_FieldHandleLookupSlot(table, handle);

    if (entry) {
        Gp4_ReleasePropInstance(entry->obj);
        Gp4_FieldHandleClearSlot(entry);
    }
}
