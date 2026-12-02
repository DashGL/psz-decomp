// FUN_020bacdc - readable. matched: src/arm9/FUN_020bacdc.c
/* Disconnect the WM transport when the underlying wireless driver is idle or stopped. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 WmTransport_CheckActive(WmTransportCpp *wm)
{
    if (WmDriver_GetState() <= 1) {
        wm->Disconnect();
        return 0;
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
