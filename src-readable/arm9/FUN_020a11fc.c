// FUN_020a11fc - readable. matched: src/arm9/FUN_020a11fc.c
/* Set the visited flag bit on the active save's play-record header. */
#include <psz_ui_v2.h>

void PlayRecord_SetVisitedFlag(void)
{
    PlayRecordData *record = &SaveMgr_GetExtraBlock(SaveMgr_GetInstance())->play_record;

    record->flags |= PLAY_RECORD_VISITED_BIT;
}
