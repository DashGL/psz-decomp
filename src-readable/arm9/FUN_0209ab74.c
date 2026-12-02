// FUN_0209ab74 - readable. matched: src/arm9/FUN_0209ab74.c
/* Find the Nth occurrence of an event ID in the WorldEventTable, returning its fallback record if absent. */
#include <psz_net_ext.h>

#ifdef __cplusplus
extern "C" {
WorldEventRecCpp *WorldEventTable_FindOccurrence(WorldEventTableCpp *table, s32 target_id, s32 target_occ)
{
    s32 match_count = 0;
    s32 total_count = table->count;
    u16 search_key = NET_EXT_U16(target_id);
    s32 rec_idx = 0;

    for (; rec_idx < total_count; rec_idx++) {
        if (table->recs[rec_idx].event_id == search_key) {
            if (match_count == target_occ)
                return &table->recs[rec_idx];
            match_count++;
        }
    }
    return &table->fallback;
}
}
#endif
