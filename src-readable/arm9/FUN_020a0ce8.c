// FUN_020a0ce8 - readable. matched: src/arm9/FUN_020a0ce8.c
/* Return a pointer to the active save slot's play-record block. */
#include <psz_ui_v2.h>

PlayRecordData *PlayRecord_GetActive(void)
{
    return &SaveMgr_GetExtraBlock(SaveMgr_GetInstance())->play_record;
}
