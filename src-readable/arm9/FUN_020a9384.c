// FUN_020a9384 - readable. matched: src/arm9/FUN_020a9384.c
/* Return 1 if the active player exists and its stat meter has reached at least 10000. */
#include <psz_hud_sys.h>

int PlayerCond_CheckMeterFull(void *cond_ctx)
{
    int meter_full = 0;
    ActivePlayerActor *actor = g_ActivePlayer;

    if (actor && actor->stat_meter >= PLAYER_METER_THRESHOLD)
        meter_full = 1;
    return meter_full;
}
