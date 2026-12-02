// FUN_020c062c - readable. matched: src/arm9/FUN_020c062c.c
/* Zero all metadata fields of a friend record and clear its trailing profile payload. */
#include <psz_engine_v3.h>

void FriendRecord_Clear(FriendRecord *rec)
{
    rec->lock_flag = 0;
    rec->active_flag = 0;
    rec->rank_order = 0;
    rec->_pad03 = 0;
    rec->packed_date = 0;
    rec->friend_id = 0;
    rec->friend_code_lo = 0;
    rec->friend_code_hi = 0;
    rec->name_chars[0] = 0;
    rec->comment_head = 0;
    ProfileTail_Clear(rec->profile_tail);
}
