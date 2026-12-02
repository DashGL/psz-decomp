// FUN_02050114 - readable. matched: src/arm9/FUN_02050114.c
/* Decrement a CallbackObj countdown timer and return 1 once it falls below zero. */
#include <psz_combat.h>

s32 CallbackObj_TickCountdown(CallbackObj *cb_obj)
{
    s32 expired = 0;
    s32 *timer_ptr = &cb_obj->countdown;

    --*timer_ptr;
    if (*timer_ptr < 0)
        expired = 1;
    return expired;
}
