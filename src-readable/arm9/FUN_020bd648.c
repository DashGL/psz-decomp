// FUN_020bd648 - readable. matched: src/arm9/FUN_020bd648.c
/* Register the Wi-Fi peer receive, status, and matched callbacks with DWC. */
#include <psz_engine_ext.h>

void WifiSession_RegisterDwcCallbacks(void)
{
    DWC_SetConnectionCallbacks(0, WifiSession_OnPeerRecvCb, 0, WifiSession_OnPeerStatusCb,
                               0, WifiSession_OnMatchedCb, 0);
}
