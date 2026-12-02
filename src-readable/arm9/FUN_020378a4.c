// FUN_020378a4 - readable. matched: src/arm9/FUN_020378a4.c
/* Exit the active stage state via virtual slot 2, unlink its owner and host, and clear the slot. */
#include <psz_stage_v4.h>

void StageStateHost_ClearActiveState(StageStateHostV4 *host)
{
    StageStateChildV4 *active = host->active_state;
    if (active) {
        active->vtable[2](active);
        host->active_state->owner = 0;
        host->active_state->host = 0;
        host->active_state = 0;
    }
}
