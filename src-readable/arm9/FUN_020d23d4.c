// FUN_020d23d4 - readable. matched: src/arm9/FUN_020d23d4.c
/* Parse a GStats set-persistent-data reply (setpdr) and invoke the matching completion callback. */
#include "psz_upper_v9.h"

void Gstats_ProcessSetDataReply(const char *msg, s32 context)
{
    s32 success = Upper9_Atoi(Gstats_ValueForKeySafe(msg, g_GstatsKeySetpdr));
    s32 profile_id = Upper9_Atoi(Gstats_ValueForKeySafe(msg, g_GstatsKeyPid));
    s32 local_id = Upper9_Atoi(Gstats_ValueForKeySafe(msg, g_GstatsKeyLid));
    s32 modified = Upper9_Atoi(Gstats_ValueForKeySafe(msg, g_GstatsKeyMod));
    s32 cb_index = Gstats_FindCallback(GSTATS_CB_SET_DATA, local_id, profile_id);
    if (cb_index != -1)
        Gstats_DispatchCallback(cb_index, success, modified, 0, 0);
}
