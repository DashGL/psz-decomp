// FUN_02027b9c - readable. matched: src/arm9/FUN_02027b9c.c
/* Advance one non-blocking SOCL shutdown step: close DHCP socket, clear trash, or stop CPS. */
#include "psz_nns_arm_v3.h"

s32 SOCLi_CleanupStep(void)
{
    s32 status;

    if (g_SoclDhcpSocket) {
        status = SOCLi_CheckSocketState(g_SoclDhcpSocket);
        if (!status) {
            SOCL_Close(g_SoclDhcpSocket);
            if (SOCL_IsClosed(g_SoclDhcpSocket))
                g_SoclDhcpSocket = 0;
            status = SOCL_ERR_EINPROGRESS;
        }
        SOCL_ClearTrashList();
    } else if (!CPS_TryCleanup())
        status = SOCL_ERR_EINPROGRESS;
    else {
        WCMi_SetDcfRecvCallback(0);
        status = 0;
    }
    return status;
}
