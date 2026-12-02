// FUN_02073954 - readable. matched: src/arm9/FUN_02073954.c
/* Return 1 when both network session slot indices are non-negative. */
#include <psz_action_ui.h>

int NetSession_HasValidSlotPair(void)
{
    NetSessionGlobal *net_state = g_NetSession;

    if (net_state->slot_idx_a >= 0 && net_state->slot_idx_b >= 0)
        return 1;
    return 0;
}
