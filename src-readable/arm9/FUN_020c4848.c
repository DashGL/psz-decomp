// FUN_020c4848 - readable. matched: src/arm9/FUN_020c4848.c
/* Return 1 if the SaveCardManager singleton exists and is in ready or unformatted state. */
#include <psz_engine_v3.h>

s32 SaveCardMgr_IsAvailable(void)
{
    SaveCardManager *mgr = g_SaveCardMgr;

    if (mgr) {
        if (mgr->card_state == SAVE_STATE_UNFORMATTED)
            return 1;
        if (mgr->card_state == SAVE_STATE_READY)
            return 1;
        return 0;
    }
    return 0;
}
