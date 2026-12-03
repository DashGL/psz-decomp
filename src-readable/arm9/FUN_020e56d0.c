// FUN_020e56d0 - readable. matched: src/arm9/FUN_020e56d0.c
/* Format a GameSpy ServerBrowsing SQL-like filter query string for DWC matchmaking. */
#include "psz_upper_v4.h"

s32 DwcMatch_FormatFilterQuery(char *buf, u32 profile_id, s32 max_players, s32 match_type)
{
    return OS_SNPrintf(buf, DWC_MATCH_FILTER_BUF_SIZE, g_DwcFilterQueryFmt,
                       g_DwcFilterKeyMatchVer, DWC_MATCH_PROTO_VERSION,
                       g_DwcFilterKeyPid, profile_id, max_players, max_players,
                       g_DwcFilterKeyMatchType, match_type,
                       g_DwcFilterKeyReserved, g_DwcFilterKeyPid);
}
