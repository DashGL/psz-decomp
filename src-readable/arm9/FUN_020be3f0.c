// FUN_020be3f0 - readable. matched: src/arm9/FUN_020be3f0.c
/* Invalidate local and host peer slot indices of a WifiSession to -1. */
#include <psz_engine.h>

void WifiSession_InvalidateHostIndices(WifiSession *session)
{
    session->local_slot = WIFI_HOST_IDX_NONE;
    session->host_slot = WIFI_HOST_IDX_NONE;
}
