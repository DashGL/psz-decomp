// FUN_020be3a8 - readable. matched: src/arm9/FUN_020be3a8.c
/* Record the fatal error flag (512) on the active WifiSession when present. */
#include <psz_engine_ext.h>

void WifiSession_SetErrorFlag(void)
{
    WifiSessionExt *session = g_WifiSessionExt_G.session;

    if (session)
        session->error_flag = WIFI_ERROR_FLAG_FATAL;
}
