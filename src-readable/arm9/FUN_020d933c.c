// FUN_020d933c - readable. matched: src/arm9/FUN_020d933c.c
/* Resolve the GameSpy master server hostname for a ServerList and establish its TCP socket connection. */
#include "psz_arm9_final_d.h"

int FdSb_ServerListConnectMaster(FdSbServerList *list)
{
    FdSockAddrIn sin;
    char host_buf[0x80];
    int bucket = FdSb_HashGameName(list->query_for_game, 0x14);

    if (FdSb_HostOverrideDat.host_override)
        FdCrt_StrCpy(host_buf, FdSb_HostOverrideDat.host_override);
    else
        FdCrt_Sprintf(host_buf, FdSb_MasterHostFmtDat, list->query_for_game, bucket);
    sin.sin_family = 2;
    sin.sin_port = 0xee70;
    sin.sin_addr = FdGs_InetAddr(host_buf);
    if (sin.sin_addr == 0xffffffffu) {
        FdHostEnt *he = FdNet_GetHostByName(host_buf);
        u8 *src, *dst;
        if (!he)
            return 2;
        dst = FD_AS_U8_PTR(&sin.sin_addr);
        src = FD_AS_U8_PTR(he->h_addr_list[0]);
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
    }
    if (list->sock == -1) {
        list->sock = FdGs_SocketCreate(2, 1, 0);
        if (list->sock == -1)
            return 1;
    }
    if (FdGs_SocketConnect(list->sock, &sin, sizeof(FdSockAddrIn))) {
        FdGs_SocketClose(list->sock);
        list->sock = -1;
        return 3;
    }
    return 0;
}
