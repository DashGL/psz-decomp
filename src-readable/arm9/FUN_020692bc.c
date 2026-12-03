// FUN_020692bc - readable. matched: src/arm9/FUN_020692bc.c
/* Send the PXI command requesting a raw combined date-and-time read from ARM7 RTC. */
#include <psz_nitro_arm_v2.h>

s32 RTCi_ReadRawDateTimeAsync(void)
{
    return RTCi_SendPxiCmd(RTC_PXI_CMD_READ_DATETIME);
}
