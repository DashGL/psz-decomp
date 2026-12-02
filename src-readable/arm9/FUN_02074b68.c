// FUN_02074b68 - readable. matched: src/arm9/FUN_02074b68.c
/* Destruct a local wireless session by stopping/deleting its transport and freeing its recv buffer. */
#include <psz_gameplay_v4.h>

NetLocalSession *NetLocalSession_Dtor(NetLocalSession *session)
{
    Gp4VtblObj *xport;
    void *buf;

    session->vtable = g_NetLocalSessionVtbl;
    xport = session->transport;
    if (xport) {
        xport->vtable[2](xport);
        xport = session->transport;
        GP4_VTBL_DELETE_PTR(xport, session->transport);
    }
    buf = session->recv_buf;
    if (buf) {
        psz_delete_array(buf);
        session->recv_buf = 0;
    }
    Gp4_NetTaskBaseDtor(session);
    return session;
}
