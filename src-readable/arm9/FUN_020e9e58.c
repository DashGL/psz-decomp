// FUN_020e9e58 - readable. matched: src/arm9/FUN_020e9e58.c
/* Restore a connection's receive state after transfer and notify matchmaking on types 2..4. */
#include "psz_upper_v4.h"

void DwcTransport_OnSendComplete(s32 aid, s32 size, s32 unused_context)
{
    DwcTransportConn *slot = DwcTransport_GetConnSlot(aid);
    slot->recv_state = slot->prev_recv_state;
    switch (slot->header_type) {
    case 2:
    case 3:
    case 4:
        Upper4_DwcMatch_OnSendEvent(aid, slot->header_type, size);
        break;
    }
}
