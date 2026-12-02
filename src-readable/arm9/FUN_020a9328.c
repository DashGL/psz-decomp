// FUN_020a9328 - readable. matched: src/arm9/FUN_020a9328.c
/* Return 1 if the global active player exists and is currently alive, else 0. */
#include <psz_hud_sys.h>

int PlayerCond_CheckAlive(void *cond_ctx)
{
    int is_alive = 0;
    ActivePlayerActor *actor = g_ActivePlayer;

    if (actor && ActivePlayer_IsAlive(actor))
        is_alive = 1;
    return is_alive;
}
