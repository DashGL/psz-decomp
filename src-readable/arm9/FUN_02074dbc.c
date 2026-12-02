// FUN_02074dbc - readable. matched: src/arm9/FUN_02074dbc.c
/* Allocate the handle table's entry array and zero every entry's pointer, flags, and generation. */
#include <psz_gameplay_v3.h>

void HandleTable_Alloc(HandleTable *table)
{
    s32 idx;
    table->entries = Gp3_AllocRaw(sizeof(HandleEntry) * table->capacity);
    for (idx = 0; idx < table->capacity; idx++) {
        HandleEntry *entry = &table->entries[idx];
        entry->object = 0;
        entry->flags = 0;
        entry->generation = 0;
    }
}
