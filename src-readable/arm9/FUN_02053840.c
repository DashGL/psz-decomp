// FUN_02053840 - readable. matched: src/arm9/FUN_02053840.c
/* Return the bitmap of allowed wireless channels from hardware config, or 0x8000 if uninitialized. */
#include "psz_nitro_arm_v3.h"

u32 WM_GetAllowedChannel(void)
{
    if (WMi_CheckInitialized())
        return WM_ALLOWED_CHANNEL_UNINIT;
    return HW_WIRELESS_ALLOWED_CHANNEL;
}
