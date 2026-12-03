// FUN_020e2a98 - readable. matched: src/arm9/FUN_020e2a98.c
/* Clear the friend sync flag and stamp the current OS tick into the friend work block. */
#include "psz_upper_v4.h"

void DwcFriend_ResetSyncTimer(void)
{
    DwcFriendWork *work = g_DwcFriendGlobalsAlt.ctrl;
    if (work) {
        work->sync_flag = 0;
        UPPER4_SET_U64_WORDS(g_DwcFriendGlobalsAlt.ctrl->sync_tick_words, Upper4_OsGetTick());
    }
}
