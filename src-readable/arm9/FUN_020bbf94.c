// FUN_020bbf94 - readable. matched: src/arm9/FUN_020bbf94.c
/* Return 1 if any button in mask is currently held down, else 0. */
#include <psz_engine.h>

s32 Pad_IsHeld(u32 mask)
{
    if (mask & g_PadState_Data.held)
        return 1;
    return 0;
}
