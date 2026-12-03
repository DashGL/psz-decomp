// FUN_02027af4 - readable. matched: src/arm9/FUN_02027af4.c
/* Close all active non-DHCP user sockets and report whether any remain in active or trash lists. */
#include "psz_nns_arm_v4.h"

s32 SOCLi_CloseAllUserSockets(void)
{
    while (1) {
        OSIntrMode irq_state = OS_DisableInterrupts();
        SoclSocket4 *cur_sock = g_SoclActiveList;

        if (cur_sock) {
            SoclSocket4 *dhcp_sock = g_SoclDhcpSocket4;

            do {
                if (cur_sock != dhcp_sock && !(cur_sock->state_flags & SOCL_FLAG_CLOSING))
                    break;
                cur_sock = cur_sock->next;
            } while (cur_sock);
        }
        OS_RestoreInterrupts(irq_state);
        if (!cur_sock)
            break;
        SOCL_Close(cur_sock);
    }
    if (!g_SoclActiveList || (g_SoclActiveList == g_SoclDhcpSocket4 && !g_SoclActiveList->next)) {
        if (!g_SoclTrashList)
            return 0;
    }
    return SOCL_ERR_EINPROGRESS_V4;
}
