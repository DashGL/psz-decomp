// FUN_020d2524 - readable. matched: src/arm9/FUN_020d2524.c
/* Dispatch a queued GStats callback by type and remove its entry from the active callback list. */
#include "psz_upper_v9.h"

void Gstats_DispatchCallback(s32 cb_index, s32 success, s32 modified, const void *data, s32 data_len)
{
    GstatsCallbackEntry *entry;
    void *fn;

    if (cb_index < 0)
        return;
    if (cb_index >= Gs_ArrayLength(g_GstatsState.callback_list))
        return;
    entry = Gs_ArrayNth(g_GstatsState.callback_list, cb_index);
    fn = entry->callback;
    if (fn) {
        switch (entry->type) {
        case GSTATS_CB_AUTH:
            UPPER9_CALL_GSTATS_AUTH(fn, entry->local_id, entry->profile_id, success, data, entry->instance);
            break;
        case GSTATS_CB_GET_DATA:
            UPPER9_CALL_GSTATS_GET(fn, entry->local_id, entry->profile_id, entry->persist_type, entry->data_index, success, modified, data, data_len, entry->instance);
            break;
        case GSTATS_CB_SET_DATA:
            UPPER9_CALL_GSTATS_SET(fn, entry->local_id, entry->profile_id, entry->persist_type, entry->data_index, success, modified, entry->instance);
            break;
        case GSTATS_CB_GET_PID:
            UPPER9_CALL_GSTATS_PID(fn, entry->local_id, entry->profile_id, success, entry->instance);
            break;
        }
    }
    Gs_ArrayDeleteAt(g_GstatsState.callback_list, cb_index);
}
