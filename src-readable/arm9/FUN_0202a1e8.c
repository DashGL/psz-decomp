// FUN_0202a1e8 - readable. matched: src/arm9/FUN_0202a1e8.c
/* Encrypt or decrypt an SSL record payload in place using the connection's RC4 state. */
#include "psz_nns_arm_v3.h"

s32 CPSi_SslRc4CryptRecord(CpsSslConnection *ssl, u8 *payload, s32 length)
{
    CPSi_Rc4Crypt(ssl->rc4_ctx, payload, length);
    return length;
}
