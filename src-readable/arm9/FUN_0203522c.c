// FUN_0203522c - readable. matched: src/arm9/FUN_0203522c.c
/* Allocate and zero-initialize the global entity lookup table. */
#include <psz_stage_v2.h>

s32 EntityTable_Create(void)
{
    void *table_mem = psz_new(ENTITY_TABLE_ALLOC_SIZE);
    if (table_mem)
        MI_CpuFill8(table_mem, 0, ENTITY_TABLE_ALLOC_SIZE);
    g_EntityTable = table_mem;
    return 1;
}
