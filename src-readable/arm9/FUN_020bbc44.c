// FUN_020bbc44 - readable. matched: src/arm9/FUN_020bbc44.c
/* Queue a broadcast multiplayer packet on WM port 12, flagging send error on failure. */
#include <psz_engine_v4.h>

s32 WmTransport_SetMPData(void *buf, u32 size)
{
    if (WM_SetMPDataToPort(
            WmTransport_OnSendMpCb, 0, buf, size,
            WM_AID_BROADCAST, WM_MP_PORT_GAME, WM_MP_PRIO_NORMAL) != WM_ERRCODE_OPERATING) {
        g_WmState.send_error = 1;
        return 0;
    }
    return 1;
}
