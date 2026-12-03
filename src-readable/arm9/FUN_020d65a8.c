// FUN_020d65a8 - readable. matched: src/arm9/FUN_020d65a8.c
/* Check QR2 heartbeat, retry, and keep-alive timers and transmit state updates when due. */
#include "psz_upper_v9.h"

void Qr2_CheckSendHeartbeat(Qr2Record *qrec)
{
    u32 current_ms = Gs_CurrentTime();
    if (qrec->hbsock == QR2_SOCK_INVALID)
        return;
    if (qrec->is_public_retry > 0 && current_ms - qrec->last_heartbeat > QR2_RETRY_TIMEOUT_MS) {
        if (qrec->is_public_retry >= QR2_MAX_RETRY_COUNT) {
            qrec->is_public_retry = 0;
            qrec->add_error_cb(5, g_Qr2HeartbeatErrStr, qrec->user_data);
            return;
        }
        Qr2_SendStateChanged(qrec, QR2_STATE_EXITED);
        qrec->is_public_retry++;
    } else if (qrec->listed_state && current_ms - qrec->last_heartbeat > QR2_RETRY_TIMEOUT_MS)
        Qr2_SendStateChanged(qrec, QR2_STATE_CHANGED);
    else if (current_ms - qrec->last_heartbeat > QR2_HEARTBEAT_INTERVAL_MS || !qrec->last_heartbeat || current_ms < qrec->last_heartbeat)
        Qr2_SendStateChanged(qrec, QR2_STATE_HEARTBEAT);
    if (Gs_CurrentTime() - qrec->last_keepalive > QR2_KEEPALIVE_TIMEOUT_MS)
        Qr2_SendKeepAlive(qrec);
}
