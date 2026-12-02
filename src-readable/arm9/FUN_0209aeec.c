// FUN_0209aeec - readable. matched: src/arm9/FUN_0209aeec.c
/* Return 1 if the WorldEventMgr singleton exists and is in the ready state (3). */
#include <psz_world_fx.h>

s32 WorldEventMgr_IsReady(void)
{
    s32 is_ready = 0;

    if (g_WorldEventMgr && g_WorldEventMgr->state == WORLD_EVENT_STATE_READY)
        is_ready = 1;
    return is_ready;
}
