// FUN_0202ced0 - readable. matched: src/arm9/FUN_0202ced0.c
/* Perform multi-precision 16-bit-limb long division, writing optional quotient and remainder. */
#include "psz_nns_arm_v4.h"

void CPSi_BigIntDivMod(u16 *quotient, const u16 *numerator, const u16 *denominator, u16 *remainder, s32 limb_count, u16 *workspace)
{
    s32 shift_idx, den_len, num_len;
    u32 q_digit;
    u16 *q_buf = workspace + limb_count;
    u16 *r_buf = q_buf + limb_count;
    u64 div_top;

    MI_CpuFill8(q_buf, 0, NNS4_U32(limb_count) * 4);
    num_len = CPSi_BigIntNormLen4(numerator, limb_count);
    den_len = CPSi_BigIntNormLen4(denominator, limb_count);
    if (num_len > 0 && den_len > 0) {
        shift_idx = limb_count - num_len + den_len - 1;
        if (shift_idx >= limb_count)
            MI_CpuCopy8(numerator, r_buf, NNS4_U32(limb_count) * 2);
        else {
            MI_CpuCopy8(numerator, q_buf + shift_idx, NNS4_U32(num_len) * 2);
            if (den_len > 2)
                div_top = CPSi_BigIntLoad3LimbsHigh64(denominator + den_len - 1);
            else if (den_len > 1)
                div_top = CPSi_BigIntLoad2LimbsHigh64(denominator + den_len - 1);
            else
                div_top = CPSi_BigIntLoad1LimbHigh64(denominator + den_len - 1);
            for (; shift_idx < limb_count; shift_idx++) {
                MSL_MemMove4(q_buf + 1, q_buf, NNS4_U32(2 * limb_count - 1) * 2);
                q_digit = NNS4_U32(CPSi_BigIntLoad4LimbsHigh64(r_buf + den_len) / div_top);
                if (q_digit > CPS_BIGINT_LIMB_MAX)
                    q_digit = CPS_BIGINT_LIMB_MAX;
                for (;;) {
                    CPSi_BigIntMulU164(workspace, denominator, NNS4_U16(q_digit), limb_count);
                    if (CPSi_BigIntCompare4(r_buf, workspace, limb_count) >= 0)
                        break;
                    q_digit--;
                }
                CPSi_BigIntSub4(r_buf, r_buf, workspace, limb_count);
                *q_buf = NNS4_U16(q_digit);
            }
        }
    }
    if (quotient)
        MI_CpuCopy8(q_buf, quotient, NNS4_U32(limb_count) * 2);
    if (remainder)
        MI_CpuCopy8(r_buf, remainder, NNS4_U32(limb_count) * 2);
}
