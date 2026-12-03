// FUN_0202af78 - readable. matched: src/arm9/FUN_0202af78.c
/* Generate SSLv3 pre-master secret, PKCS#1 v1.5 pad and RSA-encrypt it, and transmit ClientKeyExchange. */
#include "psz_arm_tail_v1.h"

void CPSi_SslSendClientKeyExchange(char *conn)
{
    u8 *ssl = AT1_PTR_AT(conn, 12);
    u16 *limbs, *input, *exponent, *modulus;
    u8 *record;
    int limb_count;
    u8 *padded, *write_ptr;
    int mod_len, idx;
    u32 old_prio;

    if (ssl[0x5ac])
        CPSi_SslSendRaw(g_CpsSslAlertBytes, 7, 0, 0, conn);
    ssl[0] = 3;
    ssl[1] = 0;
    CPSi_SslFillRandomNonZero(ssl + 2, 46);
    mod_len = AT1_S32_AT(ssl, 0x594);
    limb_count = AT1_INT(AT1_U32(mod_len) << 1) / 2;
    padded = g_CpsSslAllocFn(mod_len);
    if (!padded) {
        ssl[0x455] = 9;
        return;
    }
    padded[0] = 0;
    padded[1] = 2;
    CPSi_SslFillRandomNonZero(padded + 2, mod_len - 51);
    padded[mod_len - 49] = 0;
    AT1_MI_CpuCopy8(ssl, padded + mod_len - 48, 48);
    limbs = g_CpsSslAllocFn(AT1_U32(limb_count) << 3);
    if (!limbs) {
        g_CpsSslFreeFn(padded);
        ssl[0x455] = 9;
        return;
    }
    input = limbs + limb_count;
    exponent = input + limb_count;
    modulus = exponent + limb_count;
    CPSi_BigIntFromBytes(input, padded, mod_len, limb_count);
    CPSi_BigIntFromBytes(exponent, AT1_ADD_BYTES(ssl, CPS_SSL_EXP_OFF), AT1_S32_AT(ssl, CPS_SSL_EXP_OFF + 8), limb_count);
    CPSi_BigIntFromBytes(modulus, AT1_ADD_BYTES(ssl, CPS_SSL_MOD_OFF), mod_len, limb_count);
    old_prio = CPSi_LowerThreadPrio();
    CPSi_BigIntModExp(limbs, input, exponent, limb_count, modulus);
    CPSi_RestoreThreadPrio(old_prio);
    record = g_CpsSslAllocFn(mod_len + 73);
    if (!record) {
        g_CpsSslFreeFn(padded);
        g_CpsSslFreeFn(limbs);
        ssl[0x455] = 9;
        return;
    }
    record[0] = 22;
    record[1] = 3;
    record[2] = 0;
    record[3] = (mod_len + 4) >> 8;
    record[4] = mod_len + 4;
    record[5] = 16;
    record[6] = mod_len >> 16;
    record[7] = mod_len >> 8;
    record[8] = mod_len;
    write_ptr = record + 9;
    if (mod_len & 1) {
        record[9] = limbs[mod_len / 2];
        write_ptr = record + 10;
    }
    for (idx = mod_len / 2 - 1; idx >= 0; --idx) {
        write_ptr[0] = limbs[idx] >> 8;
        write_ptr[1] = limbs[idx];
        write_ptr += 2;
    }
    CPSi_SslSendRaw(record, mod_len + 9, 0, 0, conn);
    CPSi_SslHashHandshake(ssl, record + 5, mod_len + 4);
    g_CpsSslFreeFn(record);
    g_CpsSslFreeFn(limbs);
    g_CpsSslFreeFn(padded);
}
