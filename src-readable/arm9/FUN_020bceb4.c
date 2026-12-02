// FUN_020bceb4 - readable. matched: src/arm9/FUN_020bceb4.c
/* Construct a 24-byte friend status record by clearing its name payload and status header. */
#include <psz_engine_v4.h>

FriendStatusRec *FriendStatusRec_Ctor(FriendStatusRec *rec)
{
    FriendName_Reset(rec->payload);
    MI_CpuFill8(rec->payload, 0, DWC_FRIEND_PAYLOAD_BYTES);
    FriendStatusRec_Reset(rec);
    return rec;
}
