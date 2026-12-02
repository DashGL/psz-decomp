// FUN_020bbf6c - readable. matched: src/arm9/FUN_020bbf6c.c
/* Return 1 if any button in mask is currently repeating, else 0. */
#include <psz_engine.h>

s32 Pad_IsRepeatPressed(u32 mask)
{
    if (mask & g_PadState_D.repeated)
        return 1;
    return 0;
}
