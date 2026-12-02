// FUN_020be3e0 - readable. matched: src/arm9/FUN_020be3e0.c
/* Reset local and host peer slot indices of a WifiSession to zero. */
#include <psz_engine.h>

void WifiSession_ResetHostIndices(WifiSession *session)
{
    session->local_slot = 0;
    session->host_slot = 0;
}
