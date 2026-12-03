// FUN_02052f80 - readable. matched: src/arm9/FUN_02052f80.c
/* Return WM_ERRCODE_SUCCESS if Wireless Manager is initialized, otherwise WM_ERRCODE_ILLEGAL_STATE. */
#include "psz_nitro_arm_v4.h"

s32 WMi_CheckInitialized(void)
{
    return g_WmGlobal.initialized ? WM_ERRCODE_SUCCESS : WM_ERRCODE_ILLEGAL_STATE;
}
