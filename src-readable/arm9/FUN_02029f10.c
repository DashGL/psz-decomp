// FUN_02029f10 - readable. matched: src/arm9/FUN_02029f10.c
/* Complete SSL key exchange: derive master secret, cache session, generate keys, and set state 5. */
#include "psz_nns_arm_v3.h"

void CPSi_SslCompleteKeyExchange(CpsSslConnection *ssl, s32 peer_key)
{
    CPSi_SslProcessKeyExchange(ssl, peer_key, ssl->key_exchange_len);
    CPSi_SslDeriveMasterSecret(ssl);
    CPSi_SslStoreSessionCache(ssl, 0, 0);
    CPSi_SslDeriveKeyMaterial(ssl);
    ssl->ssl_state = CPS_SSL_STATE_KEY_EXCHANGED;
}
