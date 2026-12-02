// FUN_02074df4 - readable. matched: src/arm9/FUN_02074df4.c
/* Release all objects stored in a handle table and free the backing entry array. */
#include <psz_gameplay_v3.h>

void HandleTable_FreeAll(HandleTable *table)
{
    s32 idx;
    if (table->entries) {
        for (idx = 0; idx < table->capacity; idx++)
            Gp3_HandleObjectRelease(table->entries[idx].object);
        Gp3_FreeRaw(table->entries);
        table->entries = 0;
    }
}
