// FUN_020a11b4 - readable. matched: src/arm9/FUN_020a11b4.c
/* Invoke the play-record kill-tracker reset helper for the specified number of entries. */
#include <psz_ui_v6.h>

#ifdef __cplusplus
extern "C" {
#endif

void PlayRecord_ResetTrackerRange(s32 entry_count)
{
    s32 entry_idx;

    for (entry_idx = 0; entry_idx < entry_count; entry_idx++)
        UiV6_GetPlayerSaveBlock(UiV6_GetPlayerSession())->play_record.reset_kill_tracker();
}

#ifdef __cplusplus
}
#endif
