// FUN_020d6674 - readable. matched: src/arm9/FUN_020d6674.c
/* Trigger a QR2 state-changed heartbeat or defer it if within the rate-limit interval. */
#include "psz_upper_v5.h"

void Qr2_SendStateChanged(Qr2Rec *rec)
{
    if (!rec)
        rec = g_Qr2DefaultRec;
    if (rec->listed_state) {
        if (UPPER5_TO_U32(GsTime_CurrentMs()) - rec->last_heartbeat < QR2_STATE_CHANGE_INTERVAL_MS)
            rec->user_state_changed = 1;
        else {
            Qr2_SendHeartbeat(rec, 1);
            rec->user_state_changed = 0;
        }
    }
}
