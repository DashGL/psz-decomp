// FUN_02069f4c - readable. matched: src/arm9/FUN_02069f4c.c
/* Return the number of reserved sound commands currently in flight on ARM7. */
#include "psz_nitro_arm_v4.h"

s32 SND_CountReservedCommand(void)
{
    return SND_COMMAND_POOL_CAPACITY - SND_CountFreeCommand() - SND_CountWaitingCommand();
}
