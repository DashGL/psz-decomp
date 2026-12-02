// FUN_02073310 - readable. matched: src/arm9/FUN_02073310.c
/* Return the current network session sub-mode byte. */
#include <psz_action_ui.h>

int NetSession_GetSubMode(void)
{
    return g_NetSessionSub[0].sub_mode;
}
