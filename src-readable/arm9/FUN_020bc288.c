// FUN_020bc288 - readable. matched: src/arm9/FUN_020bc288.c
/* Return nonzero if the stylus is currently held against the touch screen. */
#include <psz_engine.h>

s32 Touch_IsHeld(void)
{
    return g_TouchState_G.held;
}
