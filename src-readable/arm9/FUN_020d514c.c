// FUN_020d514c - readable. matched: src/arm9/FUN_020d514c.c
/* Format an IPv4 address and/or port into a caller buffer or rotating static buffer. */
#include "psz_upper_v8.h"

char *Gti2_AddressToString(s32 ip, s32 port, char *out_buf)
{
    if (!out_buf) {
        g_Gti2AddrStrBufIdx ^= 1;
        out_buf = g_Gti2AddrStrBuf + g_Gti2AddrStrBufIdx * GTI2_ADDR_STR_BUF_STRIDE;
    }
    if (ip) {
        Gti2InAddr addr_in;
        addr_in.addr = ip;
        if (port)
            Upper8_OsSPrintf(out_buf, g_Gti2AddrPortFmt, Upper8_InetNtoa(addr_in), port);
        else
            Upper8_OsSPrintf(out_buf, g_Gti2AddrOnlyFmt, Upper8_InetNtoa(addr_in));
    } else if (port)
        Upper8_OsSPrintf(out_buf, g_Gti2PortOnlyFmt, port);
    else
        out_buf[0] = 0;
    return out_buf;
}
