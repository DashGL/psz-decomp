// FUN_0202b388 - readable. matched: src/arm9/FUN_0202b388.c
/* Complete any partially received SSL record or pump incoming records until app data is ready. */
#include "psz_nns_arm_v4.h"

u8 *CPSi_SslReadWait(u32 *out_len, CpsSoc4 *soc)
{
    CpsSslConnection4 *ssl = soc->ssl_ctx;

    if (ssl->rx_buf && !ssl->rx_ready) {
        if (CPSi_SslReadExact4(ssl->rx_buf + ssl->rx_offset, ssl->rx_len - ssl->rx_offset, soc)) {
            g_CpsFreeFn4(ssl->rx_buf);
            ssl->rx_buf = 0;
            *out_len = 0;
            return 0;
        }
        CPSi_SslProcessRecord(ssl, ssl->rx_buf);
        if (!ssl->rx_ready)
            ssl->rx_buf = 0;
    }
    while (!ssl->rx_buf) {
        if (CPSi_SslReadHandshakeMsg(soc) == CPS_SSL_STATE_ERROR) {
            *out_len = 0;
            return 0;
        }
    }
    *out_len = ssl->rx_len - ssl->rx_offset;
    return ssl->rx_buf + ssl->rx_offset;
}
