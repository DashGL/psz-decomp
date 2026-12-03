// FUN_020dc6ec - readable. matched: src/arm9/FUN_020dc6ec.c
/* Decode an obfuscated shared-AP record and copy its 10-byte key if the magic matches. */
#include "psz_upper_v5.h"

void DwcBm_DecodeSharedApKey(const void *encoded_in, void *key_out)
{
    u8 plain_buf[24];
    u32 cmp_res;
    DwcBm_DecodeRecord(encoded_in, plain_buf);
    cmp_res = Upper5_MemCmp(plain_buf, g_DwcBmSharedApMagic, DWC_BM_SHARED_HDR_LEN);
    if (!cmp_res)
        Upper5_MiCpuCopy8(plain_buf + DWC_BM_SHARED_HDR_LEN, key_out, DWC_BM_SHARED_KEY_LEN);
}
