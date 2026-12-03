// FUN_020692cc - readable. matched: src/arm9/FUN_020692cc.c
/* Send the PXI command requesting a raw calendar date read from ARM7 RTC. */
#include <psz_nitro_arm_v2.h>

s32 RTCi_ReadRawDateAsync(void)
{
    return RTCi_SendPxiCmd(RTC_PXI_CMD_READ_DATE);
}
