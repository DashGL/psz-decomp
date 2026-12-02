// FUN_020bc220 - readable. matched: src/arm9/FUN_020bc220.c
/* Hit-test the given screen rectangle when a new touch trigger occurred this frame. */
#include <psz_engine.h>

s32 Touch_HitTestTriggered(void *rect)
{
    s32 hit = g_TouchState_D.triggered;

    if (hit)
        hit = Touch_HitTestRect(rect);
    return hit;
}
