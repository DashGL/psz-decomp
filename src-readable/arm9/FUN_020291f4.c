// FUN_020291f4 - readable. matched: src/arm9/FUN_020291f4.c
/* Verify an X.509 certificate's PKCS#1 v1.5 RSA signature against the computed TBS digest. */
#include "psz_nns_arm_v4.h"

s32 CPSi_X509VerifySignature(CpsSslConnection4 *ssl, const CpsX509KeyInfo4 *pub_key)
{
    u16 *work_buf, *sig_limbs, *exp_limbs, *mod_limbs;
    u32 saved_prio;
    s32 limb_count, verify_err, pad_idx;
    u8 *decrypted;

    if (!ssl->cert_signature || !ssl->cert_signature_len || !pub_key->exponent_data ||
        !pub_key->exponent_len || !pub_key->modulus_data || !pub_key->modulus_len)
        return CPS_X509_ERR_BAD_SIG;
    limb_count = NNS4_S32(pub_key->modulus_len << 1) / 2;
    work_buf = g_CpsAllocFnUnk(NNS4_U32(limb_count) << 3);
    if (!work_buf)
        return CPS_X509_ERR_BAD_SIG;
    sig_limbs = work_buf + limb_count;
    exp_limbs = sig_limbs + limb_count;
    mod_limbs = exp_limbs + limb_count;
    CPSi_BigIntFromBEBytes4(sig_limbs, ssl->cert_signature, ssl->cert_signature_len, limb_count);
    CPSi_BigIntFromBEBytes4(exp_limbs, pub_key->exponent_data, pub_key->exponent_len, limb_count);
    CPSi_BigIntFromBEBytes4(mod_limbs, pub_key->modulus_data, pub_key->modulus_len, limb_count);
    saved_prio = CPSi_SslEnterPriority4();
    CPSi_BigIntModExp(work_buf, sig_limbs, exp_limbs, limb_count, mod_limbs);
    CPSi_SslRestorePriority4(saved_prio);
    CPSi_BigIntToBEBytes4(sig_limbs, work_buf, pub_key->modulus_len, limb_count);
    decrypted = NNS4_U8_PTR(sig_limbs);
    verify_err = 0;
    if (decrypted[0] || decrypted[1] != 1)
        verify_err = CPS_X509_ERR_BAD_SIG;
    else {
        s32 mod_len = pub_key->modulus_len;

        for (pad_idx = 2; pad_idx < mod_len; ++pad_idx) {
            if (decrypted[pad_idx] != CPS_X509_PKCS1_PAD_BYTE)
                break;
        }
        if (pad_idx + 1 >= mod_len || decrypted[pad_idx] ||
            decrypted[pad_idx + 1] != CPS_X509_ASN1_SEQ_TAG ||
            MSL_MemCmp4(ssl->cert_digest, decrypted + mod_len - ssl->cert_digest_len, ssl->cert_digest_len))
            verify_err = CPS_X509_ERR_BAD_SIG;
    }
    g_CpsFreeFn4Unk(work_buf);
    return verify_err;
}
