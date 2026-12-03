// FUN_02053be0 - readable. matched: src/arm9/FUN_02053be0.c
/* Enable wireless hardware in normal (non-listening) mode with the given completion callback. */
#include "psz_nitro_arm_v3.h"

s32 WM_Enable(WMCallbackFunc callback)
{
    return WM_EnableForListening(callback, FALSE);
}
