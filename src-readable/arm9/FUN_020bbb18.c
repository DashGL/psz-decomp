// FUN_020bbb18 - readable. matched: src/arm9/FUN_020bbb18.c
/* Clear WM port callback state and initiate asynchronous WM_End shutdown. */
#include <psz_engine_v4.h>

s32 WmTransport_EndSession(void)
{
    g_WmStateRec.active_flag = 0;
    g_WmActiveAid = NET_AID_NONE;
    if (g_WmStateRec.has_port_cb) {
        if (WM_SetPortCallbackClear(g_WmStateRec.port_id))
            return 0;
        g_WmStateRec.has_port_cb = 0;
    }
    if (g_WmStateRec.link_state != WM_STATE_STOPPING && g_WmStateRec.link_state != WM_STATE_IDLE)
        g_WmStateRec.link_state = WM_STATE_STOPPING;
    if (WM_End(WmTransport_OnEndCallback) != WM_ERRCODE_OPERATING) {
        g_WmStateRec.link_state = WM_STATE_IDLE;
        return 0;
    }
    return 1;
}
