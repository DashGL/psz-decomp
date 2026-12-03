// FUN_0202b5f4 - readable. matched: src/arm9/FUN_0202b5f4.c
/* Pump the next SSL record if needed and return buffered plaintext byte count, or -1 on EOF. */
#include "psz_nns_arm_v3.h"

s32 CPSi_SslGetLength(CpsSoc *soc)
{
    CpsSslConnection *ssl = soc->ssl_ctx;

    if (!ssl->rx_buf || !ssl->rx_ready)
        CPSi_SslPumpRecord(soc);
    if (ssl->rx_buf && ssl->rx_ready)
        return NNS3_S32(ssl->rx_len - ssl->rx_offset);
    if (!ssl->rx_buf && (soc->state != CPS_TCP_STATE_ESTABLISHED || ssl->ssl_state == CPS_SSL_STATE_CLOSED))
        return -1;
    return 0;
}
