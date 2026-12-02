// FUN_020c05f8 - readable. matched: src/arm9/FUN_020c05f8.c
/* Initialize a friend record with a 64-bit friend code, allocated ID, and current RTC date. */
#include <psz_engine_v3.h>

void FriendRecord_InitWithCode(FriendRecord *rec, u32 code_lo, u32 code_hi)
{
    FriendGlobalState *state = &g_FriendState;

    FriendRecord_Clear(rec);
    rec->active_flag = 1;
    rec->friend_code_lo = code_lo;
    rec->friend_code_hi = code_hi;
    rec->friend_id = FriendId_AllocateNext();
    FriendMgr_RefreshRtcDate();
    FriendRecord_SetPackedDate(rec, state->rtc_year, state->rtc_month, state->rtc_day);
}
