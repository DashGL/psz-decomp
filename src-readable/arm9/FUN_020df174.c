// FUN_020df174 - readable. matched: src/arm9/FUN_020df174.c
/* Duplicate a key/value pair into a DwcHttpLabelTable, freeing any partial allocation on failure. */
#include "psz_upper_v9.h"

s32 DwcHttp_AddLabelValue(DwcHttpWork *http, DwcHttpLabelTable *table, const char *label, const char *value)
{
    DwcMemAllocFn allocator = http->cfg.alloc_fn;
    DwcMemFreeFn deallocator = http->cfg.free_fn;

    if (table->count > table->max_idx)
        return 0;
    table->entries[table->count].label = allocator(g_DwcHttpLabelAllocTag, Upper9_StrLen(label) + 1);
    if (table->entries[table->count].label) {
        table->entries[table->count].value = allocator(g_DwcHttpValueAllocTag, Upper9_StrLen(value) + 1);
        if (table->entries[table->count].value) {
            Upper9_StrCpy(table->entries[table->count].label, label);
            Upper9_StrCpy(table->entries[table->count].value, value);
            table->count++;
            return 1;
        }
    }
    if (table->entries[table->count].label) {
        deallocator(g_DwcHttpLabelFreeTag, table->entries[table->count].label, 0);
        table->entries[table->count].label = 0;
    }
    if (table->entries[table->count].value) {
        deallocator(g_DwcHttpValueFreeTag, table->entries[table->count].value, 0);
        table->entries[table->count].value = 0;
    }
    return 0;
}
