// FUN_020c1f3c - readable. matched: src/arm9/FUN_020c1f3c.c
/* Construct a local network session subclass and install its vtable. */
#include <psz_engine_v4.h>

NetSessionBase *LocalNetSession_Ctor(NetSessionBase *session)
{
    NetSessionBase_Ctor(session);
    session->vtbl = ENG4_TO_PTR(g_LocalNetSessionVtbl);
    return session;
}
