// FUN_020bdef0 - readable. matched: src/arm9/FUN_020bdef0.c
/* Set the dirty flag on a validated list of 1..3 friend record indices. */
#include <psz_engine_v4.h>

void DwcSession_FlagFriendsDirtyList(DwcSession *session, const s32 *indices, s32 count)
{
    if (session->friend_records && indices && count >= DWC_DIRTY_LIST_MIN && count <= DWC_DIRTY_LIST_MAX) {
        s32 entry_idx;

        for (entry_idx = 0; entry_idx < count; entry_idx++)
            session->friend_records[indices[entry_idx]].dirty = 1;
    }
}
