// FUN_0202d244 - readable. matched: src/arm9/FUN_0202d244.c
/* Compute the modular multiplicative inverse of val_limbs mod mod_limbs via extended Euclid. */
#include "psz_nns_arm_v4.h"

void CPSi_BigIntModInverse(u16 *out_inv, const u16 *val_limbs, const u16 *mod_limbs, s32 limb_count, u16 *workspace)
{
    u16 *quot_buf = workspace + limb_count;
    u16 *prev_rem = quot_buf + limb_count;
    u16 *cur_coeff = prev_rem + limb_count;
    u16 *prev_coeff = cur_coeff + limb_count;
    u16 *next_tmp = prev_coeff + limb_count;
    u16 *div_work = next_tmp + limb_count;
    s32 byte_len = limb_count << 1;

    MI_CpuCopy8(val_limbs, workspace, byte_len);
    MI_CpuCopy8(mod_limbs, prev_rem, byte_len);
    *NNS4_U16_PTR(NNS4_U8_PTR(prev_rem) + byte_len) = 1;
    while (CPSi_BigIntSign4(workspace, limb_count) > 0) {
        CPSi_BigIntDivMod(quot_buf, prev_rem, workspace, next_tmp, limb_count, div_work);
        MI_CpuCopy8(workspace, prev_rem, byte_len);
        MI_CpuCopy8(next_tmp, workspace, byte_len);
        CPSi_BigIntMul4(next_tmp, quot_buf, cur_coeff, limb_count);
        CPSi_BigIntSub4(next_tmp, prev_coeff, next_tmp, limb_count);
        MI_CpuCopy8(cur_coeff, prev_coeff, byte_len);
        MI_CpuCopy8(next_tmp, cur_coeff, byte_len);
    }
    CPSi_BigIntAdd4(prev_coeff, prev_coeff, mod_limbs, limb_count);
    CPSi_BigIntDivMod(0, prev_coeff, mod_limbs, out_inv, limb_count, div_work);
}
