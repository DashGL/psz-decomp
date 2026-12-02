// FUN_020a1100 - readable. matched: src/arm9/FUN_020a1100.c
/* Update the active save's maximum rank byte stat (slot 7) in the play record. */
#include <psz_ui_v2.h>

void PlayRecord_RecordMaxRank(u32 rank_value)
{
    PlayRecordData *record = &SaveMgr_GetExtraBlock(SaveMgr_GetInstance())->play_record;

    PlayRecord_UpdateMaxByteStat(&record->stats, PLAY_RECORD_RANK_SLOT, rank_value);
}
