// FUN_02073c14 - readable. matched: src/arm9/FUN_02073c14.c
/* Look up a network event handler by (group, index) in the global event registry and invoke it if bound. */
#include "psz_game_v8.h"

void NetEventTable_Dispatch(G8NetEventHeader *evt)
{
    G8NetEventRegistry *reg = g_G8NetEventReg;
    if (reg) {
        int group_id = evt->group;
        G8NetEventEntry *found_entry;
        do {
            if (group_id < G8_NET_EVENT_GROUP_COUNT) {
                G8NetEventEntry **group_tbl = reg->tables[group_id];
                if (group_tbl) {
                    int entry_idx = evt->index;
                    if (entry_idx < reg->counts[group_id]) {
                        found_entry = group_tbl[entry_idx];
                        if (found_entry && found_entry->callback)
                            break;
                    }
                }
            }
            found_entry = 0;
        } while (0);
        if (found_entry)
            found_entry->callback(evt);
    }
}
