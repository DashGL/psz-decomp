// FUN_02075040 - readable. matched: src/arm9/FUN_02075040.c
/* Resolve a packed handle to its bound object pointer, or NULL if invalid or expired. */
#include <psz_action_ui.h>

void *HandleTable_ResolveObject(HandleTable *table, int handle)
{
    HandleSlot *entry = HandleTable_FindSlot(table, handle);

    if (entry)
        return entry->object;
    return 0;
}
