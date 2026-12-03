// FUN_020dc2ac - readable. matched: src/arm9/FUN_020dc2ac.c
/* Clamp a WM channel index to 12, combine its lookup mask with extra flags, and apply it. */
#include "psz_upper_v3.h"

s32 DwcAc_SetWmChannelMask(s32 handle, s32 wm_arg, s32 channel_idx, u32 extra_flags)
{
    if (channel_idx > DWC_AC_MAX_WM_CHANNEL)
        channel_idx = DWC_AC_MAX_WM_CHANNEL;
    return Upper_WmSetChannel(handle, wm_arg, g_DwcAcWmChannelTable[channel_idx] | extra_flags);
}
