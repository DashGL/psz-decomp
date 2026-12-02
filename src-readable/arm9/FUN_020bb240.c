// FUN_020bb240 - readable. matched: src/arm9/FUN_020bb240.c
/* Request transition of the local wireless manager into parent host mode. */
#include <psz_engine.h>

void Wireless_RequestParentMode(void)
{
    switch (g_WirelessMgr_D.current_mode) {
    case WIRELESS_STATE_IDLE:
        g_WirelessMgr_D.current_mode = WIRELESS_STATE_BUSY;
        g_WirelessMgr_D.target_mode = WIRELESS_REQ_PARENT;
        Wireless_StartEnable();
        break;
    case WIRELESS_STATE_BUSY:
        g_WirelessMgr_D.target_mode = WIRELESS_REQ_PARENT;
        break;
    case WIRELESS_STATE_CHILD:
        g_WirelessMgr_D.current_mode = WIRELESS_STATE_BUSY;
        g_WirelessMgr_D.target_mode = WIRELESS_REQ_PARENT;
        Wireless_StepStateMachine();
        break;
    case WIRELESS_STATE_ERROR:
    case WIRELESS_STATE_PARENT:
        break;
    }
}
