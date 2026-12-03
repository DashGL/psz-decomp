// FUN_020d8978 - readable. matched: src/arm9/FUN_020d8978.c
/* Request a master-server list with the requested key fields, optionally blocking until refresh finishes. */
#include "psz_upper_v9.h"

s32 Sb_BrowserUpdate(SbServerBrowser *sb, s32 async, s32 max_servers, const u8 *basic_fields, s32 num_fields, const char *filter, s32 options, s32 limit)
{
    char field_str[SB_FIELD_BUF_SIZE] = {0};
    s32 field_len = 0;
    s32 idx;
    s32 status;
    sb->max_servers = max_servers;
    idx = 0;
    sb->dont_update = 0;
    for (; idx < num_fields; idx++) {
        const char *key_name = g_Qr2RegisteredKeyNames[basic_fields[idx]];
        if (UPPER9_TO_S32(field_len + Upper9_StrLen(key_name) + 1) >= SB_FIELD_BUF_SIZE)
            break;
        field_len += Upper9_OsSPrintf(field_str + field_len, g_SbKeyFmtStr, key_name);
        Sb_QueryEngineAddQueryKey(sb, basic_fields[idx]);
    }
    status = Sb_ServerListConnectAndSend(&sb->list, field_str, filter, options, limit);
    if (!status && !async) {
        while (sb->list.state == SB_LIST_STATE_READING || (sb->engine.active_count > 0 && !status)) {
            Gs_MsSleep(SB_SLEEP_MS);
            status = Sb_BrowserThink(sb);
        }
    }
    return status;
}
