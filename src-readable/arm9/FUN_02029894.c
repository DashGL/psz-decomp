// FUN_02029894 - readable. matched: src/arm9/FUN_02029894.c
/* Return non-zero if cipher_id is the supported SSLv3 RC4-MD5 cipher suite (0x0003). */
#include "psz_nns_arm_v3.h"

s32 CPSi_SslIsSupportedCipher(u32 cipher_id)
{
    return cipher_id == CPS_SSL_CIPHER_RC4_MD5;
}
