// FUN_020dc2c8 - readable. matched: src/arm9/FUN_020dc2c8.c
/* Start WCM asynchronous startup when WCM is in phase 1, returning the next AC state. */
#include "psz_upper_v8.h"

s32 DwcAc_BeginWcmStartup(void)
{
    s32 wcm_phase = Upper8_WcmGetPhase();
    DwcAcScanWork *scan = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_SCAN);
    switch (wcm_phase) {
    case 1: {
        s32 cfg[4];
        s32 startup_res;
        cfg[0] = scan->wcm_startup_opt;
        cfg[1] = 0;
        cfg[2] = 0;
        cfg[3] = 0;
        DwcAc_ResetScanState(0);
        startup_res = Upper8_WcmStartupAsync(cfg, UPPER8_AS_VOID_PTR(DwcAc_WcmNotifyCallback));
        if (startup_res == 1 || startup_res >= 4) {
            DwcAc_SetError(1);
            return 0x11;
        }
        break;
    }
    default:
        return 1;
    }
    return 2;
}
