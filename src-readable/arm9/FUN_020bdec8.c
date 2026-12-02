// FUN_020bdec8 - readable. matched: src/arm9/FUN_020bdec8.c
/* Set the dirty flag on all 64 friend status records when the table is allocated. */
#include <psz_engine_v4.h>

void DwcSession_FlagAllFriendsDirty(DwcSession *session)
{
    s32 idx;

    if (session->friend_records)
        for (idx = 0; idx < DWC_FRIEND_COUNT; idx++)
            session->friend_records[idx].dirty = 1;
}
