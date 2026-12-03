// FUN_020dc414 - readable. matched: src/arm9/FUN_020dc414.c
/* Poll for DHCP host IP acquisition with a 10-second timeout, configuring network once assigned. */
#include "psz_upper_v8.h"

s32 DwcAc_PollDhcpWait(DwcAcScanWorkDhcp *scan)
{
    if (Upper8_SocGetHostId()) {
        DwcAc_ConfigureNetwork(scan);
        if (scan->skip_netcheck == 1)
            return 15;
        return 13;
    }
    u64 cur_tick = Upper8_OsGetTick();
    if (UPPER8_TICKS_TO_SEC(cur_tick - scan->wait_start_tick) >= DWC_AC_DHCP_TIMEOUT_SEC) {
        UPPER8_AC_SCAN_FLAG_AT(scan, scan->selected_idx) = 1;
        return 11;
    }
    return 12;
}
