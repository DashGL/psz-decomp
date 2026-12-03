// FUN_02053f84 - readable. matched: src/arm9/FUN_02053f84.c
/* Power on the wireless hardware in active mode and invoke callback on completion. */
#include "psz_nitro_arm_v3.h"

s32 WM_PowerOn(WMCallbackFunc callback)
{
    return WMi_PowerOnEx(callback, TRUE);
}
