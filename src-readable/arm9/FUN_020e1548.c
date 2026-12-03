// FUN_020e1548 - readable. matched: src/arm9/FUN_020e1548.c
/* Create the main GT2 UDP socket on a random ephemeral port and install callbacks. */
#include "psz_upper_v6.h"

s32 DwcMain_CreateGt2Socket(void)
{
    if (g_DwcMainWork->gt2_socket)
        return 0;
    {
        u16 local_port = UPPER6_TO_U16(DwcCommon_GetRandom(DWC_GT2_EPHEMERAL_PORT_RANGE) + DWC_GT2_EPHEMERAL_PORT_BASE);
        DwcMainWork *work = g_DwcMainWork;
        s32 local_addr = Upper6_Gt2_IpPortToString(0, local_port, 0);
        s32 gt2_err = Upper6_Gt2_CreateSocket(
            &g_DwcMainWork->gt2_socket,
            local_addr,
            work->gt2_in_buf_size,
            work->gt2_out_buf_size,
            g_DwcGt2SockKey);
        if (DwcMain_HandleGt2Error(gt2_err))
            return gt2_err;
        Upper6_Gt2_SetRecvCb(g_DwcMainWork->gt2_socket, g_DwcGt2RecvTag);
        Upper6_Gt2_SetUnrecUdpCb(g_DwcMainWork->gt2_socket, g_DwcGt2UnrecUdpTag);
        return gt2_err;
    }
}
