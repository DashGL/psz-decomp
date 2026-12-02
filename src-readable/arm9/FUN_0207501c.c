// FUN_0207501c - readable. matched: src/arm9/FUN_0207501c.c
/* Resolve a packed index/generation handle against the table, returning null on mismatch. */
#include <psz_gameplay_v3.h>

HandleEntry *HandleTable_Lookup(HandleTable *table, s32 handle)
{
    if (handle != HANDLE_INVALID) {
        HandleEntry *entry = &table->entries[GP3_HANDLE_INDEX(handle)];
        if (entry->generation == GP3_HANDLE_GEN(handle))
            return entry;
    }
    return 0;
}
