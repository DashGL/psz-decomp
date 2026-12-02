// FUN_02074c80 - readable. matched: src/arm9/FUN_02074c80.c
/* Poll local wireless host events to stop the transport or mark the session synchronized. */
#include <psz_gameplay_v4.h>

void NetLocalSession_PollHost(NetLocalSession *session)
{
    Gp4VtblObj *xport;

    switch (Gp4_NetLocalPollEvent(session)) {
    case NET_POLL_CMD_STOP:
        xport = session->transport;
        xport->vtable[2](xport);
        Gp4_NetOnSessionStopped();
        session->state = NET_LOCAL_STATE_IDLE;
        break;
    case NET_POLL_CMD_SYNC:
        if (Gp4_NetTransportCheckSync(session->transport, 0) == 1)
            session->is_synced = 1;
        break;
    }
}
