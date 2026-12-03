// FUN_0205649c - readable. matched: src/arm9/FUN_0205649c.c
/* Wait for the game card bus to go idle and write an 8-byte big-endian command to REG_CARDCMD. */
#include "psz_nitro_arm_v4.h"

void CARDi_WriteRomCommand(u32 cmd_hi, u32 cmd_lo)
{
    Vu8 *card_aux = HW_REG_CARD_AUX_BASE;
    while (CARDi_IsRomBusy()) {}
    card_aux[0] = CARD_AUX_ENABLE_ROM;
    card_aux[7] = cmd_hi >> 24;
    card_aux[8] = cmd_hi >> 16;
    card_aux[9] = cmd_hi >> 8;
    card_aux[10] = cmd_hi;
    card_aux[11] = cmd_lo >> 24;
    card_aux[12] = cmd_lo >> 16;
    card_aux[13] = cmd_lo >> 8;
    card_aux[14] = cmd_lo;
}
