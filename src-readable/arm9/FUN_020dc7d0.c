// FUN_020dc7d0 - readable. matched: src/arm9/FUN_020dc7d0.c
/* Compute the SHA-1 digest of a 24-byte input and copy 13 bytes starting at offset 3. */
#include "psz_upper_v5.h"

void DwcBm_ComputeSha1Slice(const void *input_data, void *slice_out)
{
    DwcBmSha1Work sha1_work;
    Upper5_Sha1Init(sha1_work.context);
    Upper5_Sha1Update(sha1_work.context, input_data, DWC_BM_SHA1_INPUT_LEN);
    Upper5_Sha1Finish(sha1_work.digest, sha1_work.context);
    Upper5_MiCpuCopy8(sha1_work.digest + DWC_BM_SHA1_SLICE_OFFSET, slice_out, DWC_BM_SHA1_SLICE_LEN);
}
