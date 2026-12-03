// FUN_02053440 - readable. matched: src/arm9/FUN_02053440.c
/* Query the Wireless Manager status pointer, returning 0 if WM is uninitialized. */
#include "psz_nitro_arm_v3.h"

WMStatus *WM_GetState(void)
{
    if (WMi_CheckInitialized())
        return 0;
    return g_WmBufPtrs[1]->status;
}
