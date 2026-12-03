// FUN_020e9bc0 - readable. matched: src/arm9/FUN_020e9bc0.c
/* Clear the DWC transport control pointer and reset transport auxiliary state. */
#include "psz_upper_v4.h"

void DwcTransport_Shutdown(void)
{
    g_DwcTransportCtrl = 0;
    Upper4_DwcTransport_ClearCtrl();
}
