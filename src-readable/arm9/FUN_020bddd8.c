// FUN_020bddd8 - readable. matched: src/arm9/FUN_020bddd8.c
/* Update the session match-filter enabled byte and publish the 20-byte match data block to DWC. */
#include <psz_engine_ext.h>

s32 WifiSession_UpdateMatchFilter(WifiSessionExt *session, s32 enable_flag)
{
    session->match_filter_enabled = enable_flag == 1;
    return DWC_SetMatchData(session->match_filter, WIFI_MATCH_FILTER_SIZE);
}
