// FUN_020692dc - readable. matched: src/arm9/FUN_020692dc.c
/* Send the PXI command requesting a raw time-of-day read from ARM7 RTC. */
#include <psz_nitro_arm_v2.h>

s32 RTCi_ReadRawTimeAsync(void)
{
    return RTCi_SendPxiCmd(RTC_PXI_CMD_READ_TIME);
}
