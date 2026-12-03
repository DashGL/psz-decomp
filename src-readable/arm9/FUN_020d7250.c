// FUN_020d7250 - readable. matched: src/arm9/FUN_020d7250.c
/* Clear QR2 client-message deduplication slots whose timestamps have expired. */
#include "psz_upper_v5.h"

void Qr2_ExpireClientMessages(Qr2Rec *rec)
{
    s32 slot_idx = 0;
    u32 now_ms = GsTime_CurrentMs();
    for (; slot_idx < QR2_CLIENT_MSG_SLOTS; slot_idx++, rec = UPPER5_NEXT_CLIENT_MSG_REC(rec)) {
        if (rec->client_msgs[0].active && now_ms - rec->client_msgs[0].timestamp > QR2_CLIENT_MSG_TIMEOUT_MS)
            rec->client_msgs[0].active = 0;
    }
}
