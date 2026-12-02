// FUN_020728a0 - readable. matched: src/arm9/FUN_020728a0.c
/* Allocate a 16-byte aligned buffer for six network records and initialize all entries. */
#include <psz_gameplay_v3.h>

NetRecordTable *NetRecordTable_Ctor(NetRecordTable *table)
{
    table->capacity = 0;
    table->records = 0;
    table->capacity = NET_RECORD_TABLE_CAP;
    table->records = Gp3_AllocAligned(sizeof(NetRecord) * table->capacity, NET_RECORD_TABLE_ALIGN);
    Gp3_NetRecordTableResetAll(table);
    return table;
}
