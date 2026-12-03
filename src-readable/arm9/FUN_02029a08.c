// FUN_02029a08 - readable. matched: src/arm9/FUN_02029a08.c
/* Perform RSA CRT private-key decryption over key components and export the 48-byte secret. */
#include "psz_nns_arm_v4.h"

void CPSi_SslRsaPrivateDecryptCrt(void *out_secret, const void *ciphertext, const CpsRsaCrtKey4 *priv_key)
{
    u32 limb_count;
    u16 *reg_a, *reg_b, *reg_c, *reg_d, *reg_e, *reg_f, *reg_g, *reg_h;
    u32 saved_prio;

    if (!priv_key || !priv_key->n_len)
        return;
    limb_count = NNS4_S32(priv_key->n_len << 1) / 2 + 1;
    reg_a = g_CpsAllocFnUnk(limb_count * CPS_BIGINT_CRT_WORK_MULT);
    if (!reg_a)
        return;
    reg_b = reg_a + limb_count;
    reg_c = reg_b + limb_count;
    reg_d = reg_c + limb_count;
    reg_e = reg_d + limb_count;
    reg_f = reg_e + limb_count;
    reg_g = reg_f + limb_count;
    reg_h = reg_g + limb_count;
    CPSi_BigIntFromBEBytes4(reg_a, ciphertext, priv_key->n_len, limb_count);
    CPSi_BigIntFromBEBytes4(reg_b, priv_key->dp_data, priv_key->dp_len, limb_count);
    CPSi_BigIntFromBEBytes4(reg_f, priv_key->p_data, priv_key->p_len, limb_count);
    saved_prio = CPSi_SslEnterPriority4();
    CPSi_BigIntMontModExp(reg_d, reg_a, reg_b, limb_count, reg_f);
    CPSi_BigIntFromBEBytes4(reg_b, priv_key->dq_data, priv_key->dq_len, limb_count);
    CPSi_BigIntFromBEBytes4(reg_f, priv_key->q_data, priv_key->q_len, limb_count);
    CPSi_BigIntMontModExp(reg_e, reg_a, reg_b, limb_count, reg_f);
    CPSi_SslRestorePriority4(saved_prio);
    CPSi_BigIntSub4(reg_a, reg_d, reg_e, limb_count);
    CPSi_BigIntFromBEBytes4(reg_b, priv_key->qinv_data, priv_key->qinv_len, limb_count);
    CPSi_BigIntMul4(reg_c, reg_a, reg_b, limb_count);
    CPSi_BigIntFromBEBytes4(reg_b, priv_key->q_data, priv_key->q_len, limb_count);
    CPSi_BigIntMul4(reg_a, reg_c, reg_b, limb_count);
    CPSi_BigIntAdd4(reg_c, reg_a, reg_e, limb_count);
    CPSi_BigIntFromBEBytes4(reg_b, priv_key->n_data, priv_key->n_len, limb_count);
    if (CPSi_BigIntSign4(reg_c, limb_count) < 0) {
        CPSi_BigIntNegate4(reg_c, limb_count);
        CPSi_BigIntDivMod(0, reg_c, reg_b, reg_g, limb_count, reg_h);
        CPSi_BigIntSub4(reg_g, reg_b, reg_g, limb_count);
    } else
        CPSi_BigIntDivMod(0, reg_c, reg_b, reg_g, limb_count, reg_h);
    CPSi_BigIntToBEBytes4(out_secret, reg_g, CPS_BIGINT_CRT_OUTPUT_BYTES, limb_count);
    g_CpsFreeFn4Unk(reg_a);
}
