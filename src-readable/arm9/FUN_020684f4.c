// FUN_020684f4 - readable. matched: src/arm9/FUN_020684f4.c
/* Copy the console's 6-byte wireless MAC address from shared system memory. */
#include <psz_nitro_arm_v2.h>

void OS_GetMacAddress(void *mac_out)
{
    MI_CpuCopy8(NITRO_PTR(HW_MAC_ADDRESS_ADDR), mac_out, OS_MAC_ADDRESS_LEN);
}
