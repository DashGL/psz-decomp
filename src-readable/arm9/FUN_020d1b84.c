// FUN_020d1b84 - readable. matched: src/arm9/FUN_020d1b84.c
/* Obfuscate a GP password with a seeded XOR stream and Base64-encode the output. */
#include "psz_upper_v8.h"

void Gpi_EncodePassword(const char *password, char *encoded_out)
{
    char xored[GPI_PASS_BUF_SIZE];
    u32 pass_len = Upper8_StrLen(password);
    u32 idx;
    Gs_RandSeed(GPI_PASS_XOR_SEED);
    for (idx = 0; idx < pass_len; idx++) {
        s8 key_byte = Gs_RandInt(0, GPI_PASS_RAND_MAX);
        xored[idx] = password[idx] ^ key_byte;
    }
    xored[idx] = 0;
    Gs_Base64Encode(xored, encoded_out, pass_len, 1);
}
