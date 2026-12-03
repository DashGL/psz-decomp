// FUN_02072e10 - readable. matched: src/arm9/FUN_02072e10.c
/* Allocate and populate the global 16-group network event dispatch registry from the static handler tables. */
#include "psz_game_v8.h"

void NetEventReg_InitGlobal(void)
{
    int tbl_count;
    G8NetEventRegBuild *reg;
    int entry_idx, tbl_idx, grp_idx, alloc_idx, pop_idx, pop_tbl;
    G8NetEventStaticEntry **slot_cursor;
    g_G8NetEventRegBuild = 0;
    G8NetSubA_Init(g_G8NetSubBufA);
    G8NetSubB_Init(g_G8NetSubBufB);
    reg = psz_new(sizeof(G8NetEventRegBuild));
    if (reg) {
        reg->storage = 0;
        reg->total_count = 0;
        G8NetEventReg_Clear(reg);
    }
    g_G8NetEventRegBuild = reg;
    if (!reg)
        return;
    G8NetEventReg_Clear(reg);
    tbl_count = 0;
    for (;;) {
        if (!g_G8NetStaticTables[tbl_count])
            break;
        tbl_count++;
    }
    if (!tbl_count)
        return;
    for (tbl_idx = 0; tbl_idx < tbl_count; tbl_idx++) {
        G8VolEventTablePtr *row_ptr = &g_G8NetStaticTables[tbl_idx];
        for (entry_idx = 0; ; entry_idx++) {
            G8NetEventStaticEntry *entry = &(*row_ptr)[entry_idx];
            if (entry->category < 0)
                break;
            if (entry->index + 1 > reg->counts[entry->category])
                reg->counts[entry->category] = entry->index + 1;
        }
    }
    reg->total_count = 0;
    for (grp_idx = 0; grp_idx < G8_NET_EVENT_GROUP_COUNT; grp_idx++)
        reg->total_count += reg->counts[grp_idx];
    if (!reg->total_count)
        return;
    reg->storage = G8Mem_NewArray(reg->total_count * 4);
    G8Crt_MemSet(reg->storage, 0, reg->total_count * 4);
    slot_cursor = reg->storage;
    for (alloc_idx = 0; alloc_idx < G8_NET_EVENT_GROUP_COUNT; alloc_idx++) {
        if (reg->counts[alloc_idx]) {
            reg->groups[alloc_idx] = slot_cursor;
            slot_cursor += reg->counts[alloc_idx];
        } else
            reg->groups[alloc_idx] = 0;
    }
    for (pop_tbl = 0; pop_tbl < tbl_count; pop_tbl++) {
        G8VolEventTablePtr *row_ptr = &g_G8NetStaticTables[pop_tbl];
        for (pop_idx = 0; ; pop_idx++) {
            G8NetEventStaticEntry *entry = &(*row_ptr)[pop_idx];
            if (entry->category < 0)
                break;
            reg->groups[entry->category][entry->index] = entry;
        }
    }
}
