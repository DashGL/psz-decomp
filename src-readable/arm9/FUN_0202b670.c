// FUN_0202b670 - readable. matched: src/arm9/FUN_0202b670.c
/* Fragment a two-part write into encrypted SSLv3 application-data records and send via TCP. */
#include "psz_nns_arm_v4.h"

s32 CPSi_SslWriteTwoPart(const u8 *first_buf, u32 first_len, const u8 *second_buf, u32 second_len, CpsSoc4 *soc)
{
    u8 *rec_buf;
    s32 remaining;
    s32 frag_len;
    s32 part1, part2, rec_len;
    CpsSslConnection4 *ssl = soc->ssl_ctx;
    s32 sent_total = 0;

    remaining = first_len + second_len;
    do {
        frag_len = (remaining > CPS_SSL_MAX_FRAGMENT_LEN) ? CPS_SSL_MAX_FRAGMENT_LEN : remaining;
        rec_buf = g_CpsAllocFn(frag_len + CPS_SSL_ENCRYPT_OVERHEAD);
        if (!rec_buf)
            break;
        part1 = (first_len >= NNS4_U32(frag_len)) ? NNS4_U32(frag_len) : first_len;
        part2 = frag_len - part1;
        MI_CpuCopy8(first_buf, rec_buf + CPS_SSL_REC_HDR_LEN, part1);
        first_buf += part1;
        first_len -= part1;
        MI_CpuCopy8(second_buf, rec_buf + CPS_SSL_REC_HDR_LEN + part1, part2);
        rec_buf[0] = CPS_SSL_REC_APPDATA;
        rec_buf[1] = CPS_SSL_VERSION_MAJOR_V4;
        rec_buf[2] = CPS_SSL_VERSION_MINOR_V4;
        rec_buf[3] = NNS4_U8(frag_len >> 8);
        second_buf += part2;
        rec_buf[4] = NNS4_U8(frag_len);
        rec_len = CPSi_SslEncryptRecord(ssl, rec_buf);
        if (CPSi_TcpSendRaw(rec_buf, rec_len, 0, 0, soc) < NNS4_U32(rec_len))
            frag_len = 0;
        g_CpsFreeFn4(rec_buf);
        remaining -= frag_len;
        sent_total += frag_len;
    } while (remaining && frag_len);
    return sent_total;
}
