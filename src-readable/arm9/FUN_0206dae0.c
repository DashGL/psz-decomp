// FUN_0206dae0 - readable. matched: src/arm9/FUN_0206dae0.c
/* Allocate and zero-initialize the 4-byte active-flag slot on an EnemyWaveMgr. */
#include <psz_field_ai.h>

void EnemyWaveMgr_InitFlagSlot(EnemyWaveMgr *wave_mgr)
{
    u32 *flag_slot = psz_new(ENEMY_WAVE_FLAG_SIZE);

    wave_mgr->active_flag = flag_slot;
    MI_CpuFill8(flag_slot, 0, ENEMY_WAVE_FLAG_SIZE);
    *wave_mgr->active_flag = 0;
}
