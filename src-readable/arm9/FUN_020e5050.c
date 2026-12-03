// FUN_020e5050 - readable. matched: src/arm9/FUN_020e5050.c
/* Publish current host capacity, client count, and protocol version to GP status. */
#include "psz_upper_v6.h"

s32 DwcMatch_UpdateHostStatus(void)
{
    char num_buf[12];
    char status_buf[32];
    if (Upper6_DwcMatch_GetCtrl()->match_type != DWC_MATCH_TYPE_FRIENDS_HOST)
        return 0;
    OS_SNPrintf(num_buf, 12, g_DwcIntFmtStr, Upper6_DwcMatch_GetCtrl()->target_clients + 1);
    Upper6_DwcCommon_FormatKeyValue(g_DwcKeyMaxClients, num_buf, status_buf, DWC_MATCH_SLASH_DELIM);
    OS_SNPrintf(num_buf, 12, g_DwcIntFmtStr, Upper6_DwcMatch_GetCtrl()->num_clients + 1);
    Upper6_DwcCommon_AppendKeyValue(g_DwcKeyNumClients, num_buf, status_buf, DWC_MATCH_SLASH_DELIM);
    OS_SNPrintf(num_buf, 12, g_DwcIntFmtStr, DWC_MATCH_PROTO_VERSION);
    Upper6_DwcCommon_AppendKeyValue(g_DwcKeyMatchVer, num_buf, status_buf, DWC_MATCH_SLASH_DELIM);
    return DwcFriend_SetGpStatus(DWC_FRIEND_GP_STATUS_HOST_INFO, status_buf, 0);
}
