// FUN_020d22d4 - readable. matched: src/arm9/FUN_020d22d4.c
/* Parse a GStats get-profile-ID reply (getpidr), update the callback record, and invoke its callback. */
#include "psz_upper_v9.h"

void Gstats_ProcessGetPidReply(const char *msg, s32 context)
{
    s32 profile_id = Upper9_Atoi(Gstats_ValueForKeySafe(msg, g_GstatsKeyGetpidr));
    s32 local_id = Upper9_Atoi(Gstats_ValueForKeySafe(msg, g_GstatsKeyLid));
    s32 cb_index = Gstats_FindCallback(GSTATS_CB_GET_PID, local_id, 0);
    if (cb_index != -1) {
        GstatsCallbackEntry *entry = Gs_ArrayNth(g_GstatsState.callback_list, cb_index);
        entry->profile_id = profile_id;
        Gstats_DispatchCallback(cb_index, UPPER9_BOOL_SELECT(profile_id > 0), 0, 0, 0);
    }
}
