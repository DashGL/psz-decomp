// FUN_020bbf60 - readable. matched: src/arm9/FUN_020bbf60.c
/* Return the current raw held button bitmask from PadState. */
#include <psz_engine.h>

s32 Pad_GetHeldMask(void)
{
    return g_PadState_DAT.held_now;
}
