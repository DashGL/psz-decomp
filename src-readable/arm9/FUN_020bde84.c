// FUN_020bde84 - readable. matched: src/arm9/FUN_020bde84.c
/* Mark valid DWC friends whose local record is still offline as pending (status 5). */
#include <psz_engine_v4.h>

void DwcSession_MarkIdleFriendsPend(DwcSession *session)
{
    if (session->friend_records) {
        DwcFriendData *friend_entry = FriendRoster_GetDwcFriendList();

        if (friend_entry) {
            FriendStatusRec *rec = session->friend_records;
            s32 idx;

            for (idx = 0; idx < DWC_FRIEND_COUNT; idx++, friend_entry++, rec++)
                if (DWC_IsValidFriendData(friend_entry) == 1 && !rec->status)
                    FriendStatusRec_SetStatus(rec, DWC_FRIEND_STATE_PENDING);
        }
    }
}
