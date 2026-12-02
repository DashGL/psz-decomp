// FUN_020bce00 - readable. matched: src/arm9/FUN_020bce00.c
/* Unregister the global network session pointer and free the session object. */
#include <psz_engine_v4.h>

NetSessionBase *NetSessionBase_Delete(NetSessionBase *session)
{
    g_NetSessionActive = 0;
    psz_delete(session);
    return session;
}
