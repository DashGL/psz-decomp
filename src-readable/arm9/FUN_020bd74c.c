// FUN_020bd74c - readable. matched: src/arm9/FUN_020bd74c.c
/* Forward DWC match-option callback arguments to the active WifiSession when present. */
#include <psz_engine_ext.h>

void WifiSession_OnMatchOptionCb(u32 option_a, u32 option_b, u32 option_c)
{
    WifiSessionExt *session = g_WifiSessionExt_Data.session;

    if (session)
        WifiSession_HandleMatchOption(session, option_a, option_b, option_c);
}
