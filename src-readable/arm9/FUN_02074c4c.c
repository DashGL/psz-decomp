// FUN_02074c4c - readable. matched: src/arm9/FUN_02074c4c.c
/* Poll local wireless start commands and transition the session into host or guest mode. */
#include <psz_gameplay_v4.h>

void NetLocalSession_PollStart(NetLocalSession *session)
{
    switch (Gp4_NetLocalPollEvent(session)) {
    case NET_POLL_CMD_START_HOST:
        Gp4_NetOnHostStarted();
        Gp4_NetTransportStartHost(session->transport);
        session->state = NET_LOCAL_STATE_HOST;
        break;
    case NET_POLL_CMD_START_GUEST:
        Gp4_NetOnGuestStarted();
        Gp4_NetTransportStartGuest(session->transport);
        session->state = NET_LOCAL_STATE_GUEST;
        break;
    }
}
