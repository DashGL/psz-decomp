// FUN_0202bed4 - readable. matched: src/arm9/FUN_0202bed4.c
/* Pad the MD5 message stream, append the 64-bit bit count, and output the 16-byte digest. */
#include <psz_nns_arm_v2.h>

void CPSi_Md5Final(CpsMd5Context *ctx, void *out_digest)
{
    s32 block_pos;

    CPSi_Md5CopyBytes(out_digest, ctx->bit_count, 8);
    block_pos = NNS2_S32((ctx->bit_count[0] >> 3) & 0x3fu);
    CPSi_Md5Update(ctx, k_Md5Padding,
                   block_pos < CPS_MD5_PAD_THRESHOLD ? CPS_MD5_PAD_THRESHOLD - block_pos
                                                     : CPS_MD5_PAD_BLOCK_EXT - block_pos);
    CPSi_Md5Update(ctx, out_digest, 8);
    CPSi_Md5CopyBytes(out_digest, ctx->state, CPS_MD5_DIGEST_BYTES);
}
