// FUN_020bb2d0 - readable. matched: src/arm9/FUN_020bb2d0.c
/* Request disconnect and teardown of the active local wireless session. */
#include <psz_engine.h>

void Wireless_RequestDisconnect(void)
{
    switch (g_WirelessMgr_D.current_mode) {
    case WIRELESS_STATE_IDLE:
    case WIRELESS_STATE_ERROR:
        break;
    case WIRELESS_STATE_BUSY:
        g_WirelessMgr_D.target_mode = WIRELESS_REQ_DISCONNECT;
        Wireless_StepStateMachine();
        break;
    case WIRELESS_STATE_PARENT:
    case WIRELESS_STATE_CHILD:
        g_WirelessMgr_D.current_mode = WIRELESS_STATE_BUSY;
        g_WirelessMgr_D.target_mode = WIRELESS_REQ_DISCONNECT;
        Wireless_StepStateMachine();
        break;
    }
}
