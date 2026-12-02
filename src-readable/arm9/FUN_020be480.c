// FUN_020be480 - readable. matched: src/arm9/FUN_020be480.c
/* Purge pending collision slots and clear all linked lists in the collision table. */
#include <psz_engine_ext.h>

void ColTable_ResetAll(ColSlot *col_table)
{
    ColTable_PurgePending(col_table);
    ColTable_ClearLists(col_table);
}
