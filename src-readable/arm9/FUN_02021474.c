// FUN_02021474 - readable. matched: src/arm9/FUN_02021474.c
/* Finalize a 16-bit ones'-complement checksum by inverting bits and mapping 0 to 0xffff. */
#include "psz_nns_arm_v3.h"

u32 CPSi_FinalizeChecksum(u32 sum)
{
    u32 inv = NNS3_U16(sum ^ CPS_CHECKSUM_ONES_COMP_MASK);
    return inv ? inv : CPS_CHECKSUM_ONES_COMP_MASK;
}
