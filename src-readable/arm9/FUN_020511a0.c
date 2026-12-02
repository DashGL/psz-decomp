// FUN_020511a0 - readable. matched: src/arm9/FUN_020511a0.c
/* Stop any pending encounter audio slot when the area allows release, resetting handles to -1. */
#include <psz_combat.h>

void EnemyPoolMgr_ReleasePendingAudio(EnemyPoolMgr *pool_mgr)
{
    if (COMBAT_TEST_ENUM_BOOL(pool_mgr->pending_audio_id != COMBAT_INVALID_INDEX)) {
        if (CombatArea_CanReleaseAudio(g_CombatAreaManager)) {
            CombatAudio_StopSlot(CombatAudio_GetMgr(), pool_mgr->pending_audio_slot,
                                 pool_mgr->pending_audio_id, 0, 1);
            pool_mgr->pending_audio_slot = COMBAT_INVALID_INDEX;
            pool_mgr->pending_audio_id = COMBAT_INVALID_INDEX;
        }
    }
}
