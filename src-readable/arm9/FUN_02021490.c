// FUN_02021490 - readable. matched: src/arm9/FUN_02021490.c
/* Compute the finalized 16-bit internet checksum for a contiguous buffer. */
#include "psz_nns_arm_v3.h"

u32 CPSi_CalcIpChecksum(u32 buf_addr, u32 byte_len)
{
    return CPSi_FinalizeChecksum(NNS3_U16(CPSi_CalcChecksum(buf_addr, byte_len, 0)));
}
