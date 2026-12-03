// FUN_0202b334 - readable. matched: src/arm9/FUN_0202b334.c
/* Ensure TCP is established, reset SSL state and handshake hashes, and run the SSL handshake. */
#include "psz_nns_arm_v3.h"

s32 CPSi_SslConnect(CpsSoc *soc)
{
    CpsSslConnection *ssl = soc->ssl_ctx;

    if (soc->state != CPS_TCP_STATE_ESTABLISHED && CPSi_TcpConnect(soc))
        return 1;
    ssl->ssl_state = CPS_SSL_STATE_NONE;
    ssl->handshake_flag = 0;
    ssl->record_pending = 0;
    CPSi_Sha1Init(ssl->sha1_ctx);
    CPSi_Md5Init(ssl->md5_ctx);
    return CPSi_SslRunHandshake(soc);
}
