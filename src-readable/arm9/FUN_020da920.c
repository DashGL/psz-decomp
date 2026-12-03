// FUN_020da920 - readable. matched: src/arm9/FUN_020da920.c
/* Drive one step of the DWC auto-connect state machine and return the AP type on completion or -1 on failure. */
#include "psz_upper_v9.h"

s32 DwcAc_Process(void)
{
    u32 state = DwcAc_GetState();
    if (state == DWC_AC_STATE_INIT)
        state = DwcAc_StartConnectFlow();
    else if (state < DWC_AC_STATE_CONNECT_INIT) {
        OSIntrMode irq = OS_DisableInterrupts();
        state = DwcAc_ProcessScan();
        DwcAc_SetState(state);
        OS_RestoreInterrupts(irq);
    } else if (state < DWC_AC_STATE_DISCONNECT)
        state = DwcAc_ProcessConnect();
    else if (state < DWC_AC_STATE_NET_START)
        state = DwcAc_ProcessDisconnect();
    else if (state < DWC_AC_STATE_COMPLETE)
        state = DwcAc_ProcessNetSetup();
    else if (state == DWC_AC_STATE_ERROR_CLEANUP)
        state = DwcAc_ProcessErrorCleanup();
    DwcAc_SetState(state);
    if (state == DWC_AC_STATE_COMPLETE) {
        s32 ap_type = DwcAc_GetConnectedApType();
        DwcAc_Cleanup();
        return ap_type;
    } else if (state == DWC_AC_STATE_FAILED) {
        DwcAc_Cleanup();
        return -1;
    }
    return 0;
}
