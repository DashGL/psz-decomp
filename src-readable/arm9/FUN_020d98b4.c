// FUN_020d98b4 - readable. matched: src/arm9/FUN_020d98b4.c
/* Mix the secret key and master challenge into the list challenge and seed GOA stream encryption. */
#include "psz_upper_v8.h"

void Sb_InitMasterCrypt(SbServerList *slist, const s8 *master_chal, s32 chal_len)
{
    s32 key_len = Upper8_StrLen(UPPER8_AS_CHAR_PTR(slist->secret_key));
    s8 *secret = slist->secret_key;
    s32 idx;
    for (idx = 0; idx < chal_len; idx++) {
        s32 slot = (idx * secret[idx % key_len]) % SB_CHALLENGE_LEN;
        slist->challenge[slot] ^= UPPER8_TO_S8(slist->challenge[idx % SB_CHALLENGE_LEN] ^ master_chal[idx]);
    }
    Goa_CryptInit(&slist->crypt_state, UPPER8_AS_U8_PTR(slist->challenge), SB_CHALLENGE_LEN);
}
