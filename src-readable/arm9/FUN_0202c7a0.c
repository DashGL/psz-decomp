// FUN_0202c7a0 - readable. matched: src/arm9/FUN_0202c7a0.c
/* Pad the SHA-1 message stream, append the 64-bit bit count, and output the 20-byte digest. */
#include <psz_nns_arm_v2.h>

void CPSi_Sha1Final(CpsSha1Context *ctx, void *out_digest)
{
    s32 block_pos;

    CPSi_Sha1EncodeBE32(out_digest, &ctx->count_hi, 8);
    block_pos = NNS2_S32((ctx->count_lo >> 3) & 0x3fu);
    CPSi_Sha1Update(ctx, k_Sha1Padding,
                    block_pos < CPS_MD5_PAD_THRESHOLD ? CPS_MD5_PAD_THRESHOLD - block_pos
                                                      : CPS_MD5_PAD_BLOCK_EXT - block_pos);
    CPSi_Sha1Update(ctx, out_digest, 8);
    CPSi_Sha1EncodeBE32(out_digest, ctx->state, CPS_SHA1_DIGEST_BYTES);
}
