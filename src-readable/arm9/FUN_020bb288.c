// FUN_020bb288 - readable. matched: src/arm9/FUN_020bb288.c
/* Request transition of the local wireless manager into child client mode. */
#include <psz_engine.h>

void Wireless_RequestChildMode(void)
{
    switch (g_WirelessMgr_D.current_mode) {
    case WIRELESS_STATE_IDLE:
        g_WirelessMgr_D.current_mode = WIRELESS_STATE_BUSY;
        g_WirelessMgr_D.target_mode = WIRELESS_REQ_CHILD;
        Wireless_StartEnable();
        break;
    case WIRELESS_STATE_BUSY:
        g_WirelessMgr_D.target_mode = WIRELESS_REQ_CHILD;
        break;
    case WIRELESS_STATE_PARENT:
        g_WirelessMgr_D.current_mode = WIRELESS_STATE_BUSY;
        g_WirelessMgr_D.target_mode = WIRELESS_REQ_CHILD;
        Wireless_StepStateMachine();
        break;
    case WIRELESS_STATE_ERROR:
    case WIRELESS_STATE_CHILD:
        break;
    }
}
