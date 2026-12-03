// FUN_020dbd68 - readable. matched: src/arm9/FUN_020dbd68.c
/* Clamp a Wi-Fi channel number to 13 and set its corresponding bit in DWC AC channel flags. */
#include "psz_upper_v3.h"

void DwcAc_SetChannelBit(u32 channel_num)
{
    DwcAcSlotWork *work = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_AP_CONFIG);
    if (channel_num > DWC_AC_MAX_CHANNEL_BIT)
        channel_num = DWC_AC_MAX_CHANNEL_BIT;
    work->channel_flags |= (1 << (channel_num - 1));
}
