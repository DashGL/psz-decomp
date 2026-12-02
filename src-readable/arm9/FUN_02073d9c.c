// FUN_02073d9c - readable. matched: src/arm9/FUN_02073d9c.c
/* Forward a poll tick to the core network session driver. */
#include <psz_action_ui.h>

void NetSession_Poll(void *session)
{
    NetSession_PollCore(session);
}
