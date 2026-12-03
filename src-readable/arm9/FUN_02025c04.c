// FUN_02025c04 - readable. matched: src/arm9/FUN_02025c04.c
/* Initialize the SOCL command packet pool and create the internal DHCP socket. */
#include "psz_nns_arm_v3.h"

s32 SOCLi_StartupCommandPackets(void)
{
    s32 status = SOCLi_InitCommandPacketPool(g_SoclConfigD->cmd_packet_max);

    if (status >= 0)
        g_SoclSystemState[3] = SOCL_CreateSocket(&k_SoclDhcpSocketParam);
    return status;
}
