// FUN_020bddf8 - readable. matched: src/arm9/FUN_020bddf8.c
/* Clear all 64 friend status records, synchronize online state, and clear the match flag. */
#include <psz_engine_v4.h>

void DwcSession_ResetFriendStatuses(DwcSession *session)
{
    if (session->friend_records) {
        s32 idx;

        for (idx = 0; idx < DWC_FRIEND_COUNT; idx++)
            FriendStatusRec_Reset(&session->friend_records[idx]);
    }
    DwcSession_SyncFriendOnline(session);
    DwcSession_SetMatchFlag(session, 0);
}
