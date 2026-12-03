// FUN_020214ac - readable. matched: src/arm9/FUN_020214ac.c
/* Verify a TCP or UDP packet checksum against the IPv4 pseudo-header; returns 1 on error. */
#include "psz_nns_arm_v3.h"

s32 CPSi_VerifyPseudoHeaderChecksum(const void *payload, s32 payload_len, const CpsIpv4Hdr *ip_hdr, s32 proto)
{
    u32 body_sum = CPSi_CalcChecksum(NNS3_U32(payload), NNS3_U32(payload_len), NNS3_U32(proto));
    u32 addr_sum = CPSi_CalcChecksum(NNS3_U32(&ip_hdr->src_ip_hi), 8, body_sum);
    s32 total = NNS3_S32(addr_sum) + payload_len;

    if (total & CPS_CHECKSUM_CARRY_BIT)
        total = NNS3_U16(total + 1);
    return NNS3_CPS_CHECKSUM_MISMATCH(total);
}
