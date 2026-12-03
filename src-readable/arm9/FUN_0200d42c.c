// FUN_0200d42c - readable. matched: src/arm9/FUN_0200d42c.c
/* Test whether the given 1-based state id belongs to the special state bitmask (states 1..13). */
#include "psz_arm9_final_a.h"

int FaGameState_IsSpecialState(void *context, unsigned int state_id)
{
    unsigned int zero_based = state_id - 1;
    int matched = 0;
    do {
        if (zero_based > FA_SPECIAL_STATE_MAX)
            break;
        if (!((1u << zero_based) & FA_SPECIAL_STATE_MASK))
            break;
        matched = 1;
    } while (0);
    return matched;
}
