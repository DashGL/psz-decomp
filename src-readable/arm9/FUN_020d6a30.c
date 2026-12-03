// FUN_020d6a30 - readable. matched: src/arm9/FUN_020d6a30.c
/* Encrypt a QR2 challenge with the server secret key and append its Base64 response to a buffer. */
#include "psz_upper_v8.h"

void Qr2_AddChallengeResponse(Qr2Rec *rec, Qr2Buffer *out_buf, const char *challenge, s32 challenge_len)
{
    char work_buf[QR2_CHALLENGE_BUF_SIZE];
    if (challenge_len >= 1 && challenge_len <= QR2_CHALLENGE_MAX_LEN && challenge[challenge_len - 1] == 0) {
        Upper8_StrCpy(work_buf, challenge);
        Qr2_EncryptChallenge(UPPER8_AS_U8_PTR(rec->secret_key), Upper8_StrLen(rec->secret_key), UPPER8_AS_U8_PTR(work_buf), challenge_len - 1);
        Qr2_EncodeBase64(UPPER8_AS_U8_PTR(work_buf), challenge_len - 1, out_buf->data + out_buf->len);
        out_buf->len += Upper8_StrLen(out_buf->data + out_buf->len) + 1;
    }
}
