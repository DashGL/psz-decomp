// FUN_02074bac - readable. matched: src/arm9/FUN_02074bac.c
/* Deleting destructor for a local wireless session: stop transport, free recv buffer, and release. */
#include <psz_gameplay_v4.h>

NetLocalSession *NetLocalSession_Delete(NetLocalSession *session)
{
    Gp4VtblObj *xport;

    session->vtable = g_NetLocalSessionVtbl;
    xport = session->transport;
    if (xport) {
        xport->vtable[2](xport);
        xport = session->transport;
        GP4_VTBL_DELETE_PTR(xport, session->transport);
    }
    if (session->recv_buf) {
        psz_delete_array(session->recv_buf);
        session->recv_buf = 0;
    }
    Gp4_NetTaskBaseDtor(session);
    Gp4_FreeTaskMem(session);
    return session;
}
