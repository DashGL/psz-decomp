// FUN_020c064c - readable. matched: src/arm9/FUN_020c064c.c
/* Store a packed 16-bit year/month/day stamp into a friend record. */
#include <psz_engine_v3.h>

FriendRecord *FriendRecord_SetPackedDate(FriendRecord *rec, u32 year, u32 month, u32 day)
{
    rec->packed_date = ENG3_PACK_DATE(year, month, day);
    return rec;
}
