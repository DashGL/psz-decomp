// FUN_020a1158 - readable. matched: src/arm9/FUN_020a1158.c
/* Increment a non-67 enemy's kill count in the player's play record and tag it with the active stage. */
#include <psz_ui_v6.h>

#pragma opt_propagation off
void PlayRecord_LogEnemyKill(s32 enemy_kind)
{
    if (enemy_kind != PLAY_RECORD_IGNORED_ENEMY) {
        PlayRecordBlock *record = &UiV6_GetPlayerSaveBlock(UiV6_GetPlayerSession())->play_record;
        UiV6_PlayRecordIncEnemy(&record->kill_tracker, enemy_kind);
        record = &UiV6_GetPlayerSaveBlock(UiV6_GetPlayerSession())->play_record;
        UiV6_PlayRecordTagEnemy(&record->kill_tracker, enemy_kind, g_PlayRecordKillStageTag);
    }
}
