// FUN_020d6fdc - readable. matched: src/arm9/FUN_020d6fdc.c
/* Dispatch a QR2 client message to the NATNeg cookie callback if it carries the NATNeg prefix, else to the message callback. */
#include "psz_upper_v9.h"

void Qr2_ProcessClientMessage(Qr2Record *qrec, const u8 *msg, s32 msg_len)
{
    Qr2NatNegSig sig = g_Qr2NatNegSig;
    u32 raw_cookie;
    s32 idx;
    s32 is_natneg = 1;
    if (msg_len >= QR2_NN_PKT_MIN_LEN) {
        for (idx = 0; idx < QR2_NN_SIG_LEN; idx++) {
            if (sig.bytes[idx] != msg[idx]) {
                is_natneg = 0;
                break;
            }
        }
    } else
        is_natneg = 0;
    if (is_natneg) {
        Qr2NatNegCb nn_cb;
        UPPER9_COPY_U32_BYTES(&raw_cookie, msg + QR2_NN_SIG_LEN);
        nn_cb = qrec->natneg_cb;
        if (nn_cb)
            nn_cb(UPPER9_BSWAP32_HI_BYTE(raw_cookie), qrec->user_data);
    } else {
        Qr2ClientMsgCb client_cb = qrec->client_msg_cb;
        if (client_cb)
            client_cb(msg, msg_len, qrec->user_data);
    }
}
