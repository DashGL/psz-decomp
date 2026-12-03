// FUN_02066eec - readable. matched: src/arm9/FUN_02066eec.c
/* Return 0 on retail builds to indicate the ROM is not running on an IS-NITRO emulator. */
#include <psz_nitro_arm_v2.h>

s32 OS_IsRunOnEmulator(void)
{
    return 0;
}
