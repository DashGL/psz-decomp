// FUN_020da6f8 - readable. matched: src/arm9/FUN_020da6f8.c
/* Poll for LAN broadcast responses, add discovered servers, and finish the LAN scan after timeout. */
#include "psz_upper_v9.h"

s32 Sb_ServerListThinkLan(SbServerList *slist)
{
    u8 recv_buf[SB_LAN_BUF_SIZE];
    NatNegSockAddr sender;
    s32 addr_len = QR2_SOCKADDR_LEN;
    while (Gs_CanReceiveOnSocket(slist->slsocket)) {
        if (Gs_SockRecvFrom(slist->slsocket, recv_buf, SB_LAN_MAX_RECV, 0, &sender, &addr_len) != -1) {
            if (Sb_ServerListFindByIpPort(slist, sender.ip, sender.port) == -1) {
                SbServer *server = Sb_ServerAlloc(slist, sender.ip, sender.port);
                if (Sb_ServerIsNull(server))
                    return SB_ERR_ALLOC;
                Sb_ServerSetFlags(server, SB_SERVER_FLAG_LAN_BASIC);
                Sb_ServerListAppendServer(slist, server);
            }
        }
    }
    if (Gs_CurrentTime() - slist->lan_list_start_time > SB_LAN_TIMEOUT_MS) {
        Gs_CloseSocket(slist->slsocket);
        slist->slsocket = SB_SOCK_INVALID;
        slist->state = SB_LIST_STATE_IDLE;
        slist->list_cb(slist, SB_LIST_CB_COMPLETE, g_SbNullServer, slist->instance);
    }
    return 0;
}
