// FUN_0202b268 - readable. matched: src/arm9/FUN_0202b268.c
/* Drive the SSLv3 client handshake to active state via session resumption or full key exchange. */
#include "psz_nns_arm_v4.h"

s32 CPSi_SslRunHandshake(CpsSoc4 *soc)
{
    CpsSslConnection4 *ssl = soc->ssl_ctx;
    s32 hs_state;

    CPSi_SslSendClientHello(soc);
    do {
        hs_state = CPSi_SslReadHandshakeMsg(soc);
        if (hs_state == CPS_SSL_STATE_ERROR)
            return 1;
    } while (hs_state != CPS_SSL_STATE_SERVER_DONE && !ssl->session_resumed);
    if (ssl->session_resumed) {
        CPSi_SslDeriveKeyMaterial4(ssl);
        if (CPSi_SslVerifyFinished4(soc))
            return 1;
        CPSi_SslSendChangeCipherAndFinished(soc);
    } else {
        CPSi_SslSendClientKeyExchange4(soc);
        CPSi_SslDeriveMasterSecret4(ssl);
        if (ssl->session_id_valid)
            CPSi_SslStoreSessionCache(ssl, soc->remote_ip, soc->remote_port);
        CPSi_SslDeriveKeyMaterial4(ssl);
        CPSi_SslSendChangeCipherAndFinished(soc);
        if (CPSi_SslVerifyFinished4(soc))
            return 1;
    }
    ssl->ssl_state = CPS_SSL_STATE_ACTIVE_V4;
    return 0;
}
