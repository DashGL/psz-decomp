// FUN_020d66bc - readable. matched: src/arm9/FUN_020d66bc.c
/* Shut down a QR2 instance, sending final state change, closing socket, and freeing non-static memory. */
#include "psz_upper_v8.h"

void Qr2_Shutdown(Qr2Rec *rec)
{
    if (!rec)
        rec = g_Qr2CurrentRecPtr;
    if (rec->listed_state)
        Qr2_SendStateChanged(rec, QR2_SHUTDOWN_STATE_VAL);
    if (rec->hbsock != QR2_SOCK_INVALID && rec->owns_socket)
        Gs_SocketClose(rec->hbsock);
    rec->hbsock = QR2_SOCK_INVALID;
    rec->last_heartbeat = 0;
    if (rec->owns_socket)
        Gs_SocketShutDown(rec->owns_socket);
    if (rec != &g_Qr2StaticRec)
        Gs_Free(rec);
}
