// FUN_020bbf54 - readable. matched: src/arm9/FUN_020bbf54.c
/* Return the current button repeat bitmask from PadState. */
#include <psz_engine.h>

s32 Pad_GetRepeatMask(void)
{
    return g_PadState_G.repeated;
}
