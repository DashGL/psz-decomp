// FUN_020692ec - readable. matched: src/arm9/FUN_020692ec.c
/* Send the PXI command requesting a raw RTC status register 2 read from ARM7. */
#include <psz_nitro_arm_v2.h>

s32 RTCi_ReadRawStatus2Async(void)
{
    return RTCi_SendPxiStatusCmd(RTC_PXI_CMD_READ_STATUS2);
}
