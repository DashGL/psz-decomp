// FUN_020dcc44 - readable. matched: src/arm9/FUN_020dcc44.c
/* Initialize the DWC BM WCM scan workspace and CRC16 table, then invoke WCM initialization. */
#include "psz_upper_v8.h"

s32 DwcBm_StartWcmScan(DwcBmWcmWork *wcm_work, void *config, s32 mode_arg)
{
    s32 init_res;
    if (!config)
        return -1;
    g_DwcBmWcmWork = wcm_work;
    Upper8_MiCpuFill8(g_DwcBmWcmWork, 0, DwcBm_GetWcmWorkSize());
    g_DwcBmWcmWork->state = 0;
    g_DwcBmWcmWork->scan_flags = 0;
    Upper8_Crc16InitTable(g_DwcBmWcmWork->crc16_table, DWC_BM_CRC16_POLY);
    init_res = Upper8_BmWcmInit(g_DwcBmWcmWork, config, mode_arg);
    if (init_res == DWC_BM_WCM_STATE_READY)
        return 0;
    return init_res;
}
