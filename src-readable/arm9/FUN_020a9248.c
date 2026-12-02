// FUN_020a9248 - readable. matched: src/arm9/FUN_020a9248.c
/* Copy the active player's status record and validate it if an active player exists. */
#include <psz_hud_sys.h>

int ActivePlayer_CheckStatusRecord(void)
{
    int valid_status = 0;

    if (g_ActivePlayer) {
        ActorStatusRecord local_rec = g_ActivePlayer->status_rec;
        valid_status = StatusRecord_Validate(&local_rec);
    }
    return valid_status;
}
