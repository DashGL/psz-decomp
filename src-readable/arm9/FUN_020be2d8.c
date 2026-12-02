// FUN_020be2d8 - readable. matched: src/arm9/FUN_020be2d8.c
/* Compute the modulo-187 room index from a friend status record, or -1 if non-positive. */
#include <psz_engine_v4.h>

s32 FriendStatusRec_GetRoomIndex(const FriendStatusRec *rec)
{
    s32 raw_code = rec->room_code;

    if (raw_code <= 0)
        return NET_AID_NONE;
    return ENG4_ROOM_MOD(raw_code);
}
