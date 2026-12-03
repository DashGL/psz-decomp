// FUN_020e34e0 - readable. matched: src/arm9/FUN_020e34e0.c
/* Shut down QR2 immediately if idle, or mark a deferred QR2 shutdown request. */
#include "psz_upper_v4.h"

void DwcMatch_RequestCloseOrCancel(void)
{
    if (!g_DwcMatchGlobals.qr2_active)
        Upper4_Qr2_Shutdown();
    else
        g_DwcMatchGlobals.qr2_shutdown_pending = 1;
}
