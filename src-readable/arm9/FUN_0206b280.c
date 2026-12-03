// FUN_0206b280 - readable. matched: src/arm9/FUN_0206b280.c
/* Spin-wait until all touch-panel command flags selected by command_mask clear. */
#include "psz_nitro_arm_v3.h"

u32 TP_WaitBusy(u32 command_mask)
{
    while (TP_IS_COMMAND_BUSY(command_mask)) {}
    return command_mask;
}
