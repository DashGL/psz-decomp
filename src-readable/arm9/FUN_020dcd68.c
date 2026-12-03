// FUN_020dcd68 - readable. matched: src/arm9/FUN_020dcd68.c
/* Load a WCM configuration slot via DWC BM, mapping busy status 2 to 0. */
#include "psz_upper_v3.h"

s32 DwcBm_LoadConfigSlot(void *config_slot)
{
    s32 load_res;
    if (!config_slot)
        return -1;
    g_DwcBmWorkPtr->load_state = DWC_BM_LOAD_STATE_BUSY;
    load_res = Upper_WcmLoadConfig(config_slot);
    if (load_res == DWC_BM_LOAD_RESULT_BUSY)
        load_res = 0;
    return load_res;
}
