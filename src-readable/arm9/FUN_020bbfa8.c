// FUN_020bbfa8 - readable. matched: src/arm9/FUN_020bbfa8.c
/* Return 1 if any button bit in button_mask is currently held in the global pad state. */
#include <psz_engine_v2.h>

s32 InputPad_TestHeldMask(u32 button_mask)
{
    if (button_mask & g_PadState[0].held_mask)
        return 1;
    return 0;
}
