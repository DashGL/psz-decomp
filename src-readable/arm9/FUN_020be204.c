// FUN_020be204 - readable. matched: src/arm9/FUN_020be204.c
/* Reset a friend status record header to zero and clear its 20-byte payload. */
#include <psz_engine_v4.h>

void FriendStatusRec_Reset(FriendStatusRec *rec)
{
    rec->status = 0;
    rec->sub_state = 0;
    rec->dirty = 0;
    rec->_pad03 = 0;
    MI_CpuFill8(rec->payload, 0, DWC_FRIEND_PAYLOAD_BYTES);
}
