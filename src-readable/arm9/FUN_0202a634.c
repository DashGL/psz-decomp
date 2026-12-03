// FUN_0202a634 - readable. matched: src/arm9/FUN_0202a634.c
/* Read exactly byte_len bytes from the underlying CPS TCP socket into dst_buf; returns -1 on EOF. */
#include "psz_nns_arm_v3.h"

s32 CPSi_SslReadExact(u8 *dst_buf, u32 byte_len, CpsSoc *soc)
{
    s32 chunk_len;

    do {
        u8 *rx_ptr = CPSi_TcpReadWait(&chunk_len, soc);
        if (!chunk_len)
            return -1;
        if (NNS3_U32(chunk_len) > byte_len)
            chunk_len = NNS3_S32(byte_len);
        MI_CpuCopy8(rx_ptr, dst_buf, NNS3_U32(chunk_len));
        CPSi_TcpConsume(NNS3_U32(chunk_len), soc);
        byte_len -= NNS3_U32(chunk_len);
        dst_buf += chunk_len;
    } while (NNS3_S32(byte_len) > 0);
    return 0;
}
