// FUN_020d2334 - readable. matched: src/arm9/FUN_020d2334.c
/* Parse a GStats get-persistent-data reply (getpdr) and dispatch the payload to its waiting callback. */
#include "psz_upper_v9.h"

void Gstats_ProcessGetDataReply(const char *msg, s32 context)
{
    s32 success = Upper9_Atoi(Gstats_ValueForKeySafe(msg, g_GstatsKeyGetpdr));
    s32 local_id = Upper9_Atoi(Gstats_ValueForKeySafe(msg, g_GstatsKeyLid));
    s32 profile_id = Upper9_Atoi(Gstats_ValueForKeySafe(msg, g_GstatsKeyPid));
    s32 modified = Upper9_Atoi(Gstats_ValueForKeySafe(msg, g_GstatsKeyMod));
    s32 cb_index = Gstats_FindCallback(GSTATS_CB_GET_DATA, local_id, profile_id);
    if (cb_index != -1) {
        s32 data_len = Upper9_Atoi(Gstats_ValueForKeySafe(msg, g_GstatsKeyLength));
        const char *tag = Upper9_StrStr(msg, g_GstatsTagData);
        const char *payload;
        if (!tag) {
            data_len = 0;
            payload = g_GstatsEmptyStr;
        } else
            payload = tag + GSTATS_DATA_TAG_LEN;
        Gstats_DispatchCallback(cb_index, success, modified, payload, data_len);
    }
}
