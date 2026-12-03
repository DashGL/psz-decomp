// FUN_020c7428 - readable. matched: src/arm9/FUN_020c7428.c
/* Compute the MD5 digest of input[0..length) and write it as a 32-char hex string. */
#include "psz_upper_v2.h"

void GsMd5_DigestHex(const void *input, u32 length, char *hex_out)
{
    GsMd5Workspace work;
    Md5_Init(work.context);
    Md5_Update(work.context, input, length);
    Md5_Final(work.digest, work.context);
    GsMd5_FormatHex(UPPER2_TO_PTR(work.digest), hex_out);
}
