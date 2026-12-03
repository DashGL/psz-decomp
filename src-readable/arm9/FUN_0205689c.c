// FUN_0205689c - readable. matched: src/arm9/FUN_0205689c.c
/* Issue the 0xB8 Read Chip ID command to the game card and return the 32-bit hardware ID word. */
#include "psz_nitro_arm_v4.h"

u32 CARDi_ReadRomIDCore(void)
{
    u32 ctrl_val;
    CARDi_WriteRomCommand(CARD_CMD_READ_ID_HI, 0);
    ctrl_val = g_CardRomHeader->rom_ctrl_param;
    HW_REG_ROMCTRL_VOL = ((ctrl_val & ~CARD_ROMCTRL_PAGE_SIZE_MASK)
        | CARD_ROMCTRL_READ_ID_BITS) & CARD_ROMCTRL_LATENCY_MASK;
    while (CARDi_IsRomDataWaiting()) {}
    return HW_REG_CARDDATA_VOL;
}
