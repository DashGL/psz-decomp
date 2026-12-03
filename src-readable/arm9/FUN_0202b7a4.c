// FUN_0202b7a4 - readable. matched: src/arm9/FUN_0202b7a4.c
/* Transmit an encrypted SSL close_notify alert if the session is active and clear ssl_state. */
#include "psz_nns_arm_v3.h"

void CPSi_SslClose(CpsSoc *soc)
{
    u8 alert_buf[28];
    CpsSslConnection *ssl = soc->ssl_ctx;

    if (ssl->ssl_state == CPS_SSL_STATE_ACTIVE) {
        s32 enc_len;
        alert_buf[0] = CPS_SSL_RECORD_ALERT;
        alert_buf[1] = CPS_SSL_VERSION_MAJOR;
        alert_buf[2] = CPS_SSL_VERSION_MINOR;
        alert_buf[3] = 0;
        alert_buf[4] = 2;
        alert_buf[5] = CPS_SSL_ALERT_WARNING;
        alert_buf[6] = CPS_SSL_ALERT_CLOSE_NOTIFY;
        enc_len = CPSi_SslEncryptAlert(ssl, alert_buf);
        CPSi_TcpSendRaw(alert_buf, enc_len, 0, 0, soc);
    }
    ssl->ssl_state = CPS_SSL_STATE_NONE;
}
