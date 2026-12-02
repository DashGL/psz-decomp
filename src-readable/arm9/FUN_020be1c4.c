// FUN_020be1c4 - readable. matched: src/arm9/FUN_020be1c4.c
/* Mark up to two in-range friend status records as online (status 1). */
#include <psz_engine_v4.h>

void DwcSession_MarkFriendPairOnline(DwcSession *session, s32 idx_a, s32 idx_b, u32 unused_flag)
{
    FriendStatusRec *table = session->friend_records;

    if (table) {
        if (idx_a >= 0 && idx_a < DWC_FRIEND_COUNT)
            FriendStatusRec_SetStatus(&table[idx_a], DWC_FRIEND_STATE_ONLINE);
        if (idx_b >= 0 && idx_b < DWC_FRIEND_COUNT)
            FriendStatusRec_SetStatus(&session->friend_records[idx_b], DWC_FRIEND_STATE_ONLINE);
    }
}
