// FUN_020a113c - readable. matched: src/arm9/FUN_020a113c.c
/* Increment the active save's primary play-record counter (slot 0). */
#include <psz_ui_v2.h>

void PlayRecord_IncPrimaryCount(void)
{
    PlayRecordData *record = &SaveMgr_GetExtraBlock(SaveMgr_GetInstance())->play_record;

    PlayRecord_IncCounter(&record->stats, PLAY_RECORD_PRIMARY_SLOT);
}
