// FUN_020de9ac - readable. matched: src/arm9/FUN_020de9ac.c
/* Zero-initialize the DWC HTTP SSL configuration block, attach root certs, and apply it. */
#include "psz_upper_v5.h"

void DwcHttp_InitSslConfig(DwcHttpWork *http)
{
    Upper5_MiCpuFill8(http->ssl_cfg, 0, DWC_HTTP_SSL_CFG_SIZE);
    http->cert_a_size = DWC_HTTP_CERT_A_SIZE;
    http->cert_a_ptr = http->src_cert_a;
    http->cert_b_size = DWC_HTTP_CERT_B_SIZE;
    http->cert_b_ptr = http->src_cert_b;
    Upper5_SslConfigure(http->ssl_cfg);
}
