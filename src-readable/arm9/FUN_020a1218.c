// FUN_020a1218 - readable. matched: src/arm9/FUN_020a1218.c
/* Mark the selected clear bit on the active save's play-record block. */
#include <psz_ui_v2.h>

void PlayRecord_DispatchAction(s32 clear_selector)
{
    PlayRecordData *record = &SaveMgr_GetExtraBlock(SaveMgr_GetInstance())->play_record;

    PlayRecord_SetClearBit(record, clear_selector);
}
