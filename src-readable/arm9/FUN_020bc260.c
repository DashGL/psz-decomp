// FUN_020bc260 - readable. matched: src/arm9/FUN_020bc260.c
/* Return nonzero if the stylus was released this frame. */
#include <psz_engine.h>

s32 Touch_IsReleased(void)
{
    return g_TouchState_G.released;
}
