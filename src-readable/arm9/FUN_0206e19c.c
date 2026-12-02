// FUN_0206e19c - readable. matched: src/arm9/FUN_0206e19c.c
/* Tick active enemy spawns, activate due entries, and advance phase once cleared. */
#include <psz_field_ai.h>

#ifdef __cplusplus
extern "C" {
#endif

void EnemyWaveMgr_TickWave(EnemyWaveMgr *wave_mgr)
{
    EnemyWaveMgr_UpdateSpawns(wave_mgr);
    EnemyWaveMgr_ActivateDueSpawns(wave_mgr);
    if (FIELD_BOOL_INT(!EnemyWaveMgr_CountRemaining(wave_mgr)))
        EnemyWaveMgr_SetPhase(wave_mgr, ENEMY_WAVE_PHASE_CLEARED);
}

#ifdef __cplusplus
}
#endif
