// FUN_020c06ac - readable. matched: src/arm9/FUN_020c06ac.c
/* Copy a new profile tail into a friend record, reset its rank, and refresh its date stamp. */
#include <psz_engine_v3.h>

void FriendRecord_UpdateProfile(FriendRecord *rec, const void *profile_src)
{
    FriendGlobalState *state = &g_FriendState;

    rec->rank_order = 0;
    ProfileTail_Copy(rec->profile_tail, profile_src);
    FriendMgr_RefreshRtcDate();
    FriendRecord_SetPackedDate(rec, state->rtc_year, state->rtc_month, state->rtc_day);
}
