// FUN_0202b824 - readable. matched: src/arm9/FUN_0202b824.c
/* Clear SSL connection state and release any buffered decrypted RX memory. */
#include "psz_nns_arm_v3.h"

void CPSi_SslShutdownCleanup(CpsSoc *soc)
{
    CpsSslConnection *ssl = soc->ssl_ctx;

    ssl->ssl_state = CPS_SSL_STATE_NONE;
    if (ssl->rx_buf)
        g_CpsFreeFnUnk(ssl->rx_buf);
    ssl->rx_buf = 0;
}
