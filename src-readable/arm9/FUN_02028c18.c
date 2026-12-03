// FUN_02028c18 - readable. matched: src/arm9/FUN_02028c18.c
/* Append a ", "-separated X.509 distinguished-name attribute string to dst_buf up to 255 bytes. */
#include "psz_nns_arm_v3.h"

s8 *CPSi_X509AppendNameAttr(s8 *dst_buf, const s8 *attr_src, u32 attr_len)
{
    s8 *base = dst_buf;

    if (*dst_buf) {
        do {
            ++dst_buf;
        } while (*dst_buf);
        if (NNS3_S32(dst_buf - base) >= CPS_X509_DN_MAX_LEN)
            return dst_buf;
        dst_buf[0] = ',';
        dst_buf[1] = ' ';
        dst_buf += 2;
    }
    while (attr_len-- && NNS3_S32(dst_buf - base) < CPS_X509_DN_MAX_LEN) {
        *dst_buf = *attr_src;
        ++attr_src;
        ++dst_buf;
    }
    *dst_buf = 0;
    return dst_buf;
}
