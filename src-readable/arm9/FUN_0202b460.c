// FUN_0202b460 - readable. matched: src/arm9/FUN_0202b460.c
/* Consume byte_count decrypted bytes from the SSL receive buffer, freeing it once drained. */
#include "psz_nns_arm_v3.h"

void CPSi_SslConsume(u32 byte_count, CpsSoc *soc)
{
    CpsSslConnection *ssl = soc->ssl_ctx;
    u32 remaining = ssl->rx_len - ssl->rx_offset;

    if (byte_count >= remaining) {
        if (ssl->rx_buf)
            g_CpsFreeFn(ssl->rx_buf);
        ssl->rx_buf = 0;
    } else
        ssl->rx_offset += byte_count;
}
