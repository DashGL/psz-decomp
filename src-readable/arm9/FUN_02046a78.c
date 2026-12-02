// FUN_02046a78 - readable. matched: src/arm9/FUN_02046a78.c
/* Apply primary animation slot parameter, flag active on success, and apply or restore secondary value. */
#include <psz_game_v6.h>

u32 AnimCtrlSlot_ApplyWithFallback(G6AnimCtrlSlot *slot, u32 primary_arg, u32 secondary_arg)
{
    u32 prev_val = slot->saved_val;
    u32 applied = AnimCtrlSlot_ApplyPrimary(slot, primary_arg);

    if (applied)
        slot->flags |= 8u;
    if (secondary_arg)
        AnimCtrlSlot_ApplySecondary(slot, secondary_arg);
    else
        slot->fallback_val = prev_val;
    return applied;
}
