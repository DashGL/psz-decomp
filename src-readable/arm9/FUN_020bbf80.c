// FUN_020bbf80 - readable. matched: src/arm9/FUN_020bbf80.c
/* Return 1 if any button in mask was newly pressed this frame, else 0. */
#include <psz_engine.h>

s32 Pad_IsTriggered(u32 mask)
{
    if (mask & g_PadState_DAT.triggered)
        return 1;
    return 0;
}
