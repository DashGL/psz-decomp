// FUN_020d220c - readable. matched: src/arm9/FUN_020d220c.c
/* Find the index of a pending persistent-storage callback matching profile, type, and index. */
#include "psz_upper_v8.h"

s32 Gstats_FindPersistCallback(s32 profile_id, s32 data_type, s32 slot_index)
{
    s32 idx;
    if (!g_GstatsState.persist_callbacks)
        return -1;
    for (idx = 0; idx < Gs_ArrayLength(g_GstatsState.persist_callbacks); idx++) {
        GstatsPersistCbEntry *entry = Gs_ArrayNth(g_GstatsState.persist_callbacks, idx);
        if (entry->profile_id == profile_id && entry->data_type == data_type && entry->index == slot_index)
            return idx;
    }
    return -1;
}
