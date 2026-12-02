// FUN_020bde30 - readable. matched: src/arm9/FUN_020bde30.c
/* Synchronize all 64 friend status records against the local DWC friend roster. */
#include <psz_engine_v4.h>

void DwcSession_SyncFriendOnline(DwcSession *session)
{
    if (session->friend_records) {
        DwcFriendData *friend_entry = FriendRoster_GetDwcFriendList();

        if (friend_entry) {
            FriendStatusRec *rec = session->friend_records;
            s32 idx;

            for (idx = 0; idx < DWC_FRIEND_COUNT; idx++, friend_entry++, rec++) {
                if (DWC_IsValidFriendData(friend_entry) == 1) {
                    if (DWC_IsBuddyFriendData(friend_entry) != 1)
                        FriendStatusRec_SetStatus(rec, DWC_FRIEND_STATE_ONLINE);
                } else
                    FriendStatusRec_SetStatus(rec, DWC_FRIEND_STATE_OFFLINE);
            }
        }
    }
}
