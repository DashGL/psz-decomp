// FUN_020d51c0 - readable. matched: src/arm9/FUN_020d51c0.c
/* Parse a GT2 host:port address string into an IPv4 address and host-order port with DNS lookup fallback. */
#include "psz_arm9_final_d.h"

static inline int fd_is_digit(int ch)
{
    return (ch < 0 || ch >= 0x80) ? 0 : (FdCrt_CtypeTableDat[ch] & 8);
}

int FdGt2_StringToAddress(const char *addr_str, u32 *ip_out, u16 *port_out)
{
    char host_buf[257];
    u32 ip = 0;
    u16 port;

    if (!addr_str || !addr_str[0]) {
        port = 0;
        ip = 0;
    } else {
        char *colon = FdCrt_StrChr(addr_str, ':');
        if (!colon)
            port = 0;
        else {
            const char *digit_cur;
            int port_val;
            if (colon == addr_str) {
                addr_str = 0;
                ip = 0;
            } else {
                int host_len = colon - addr_str;
                if (host_len >= 256)
                    FdCrt_AssertFail(FdGt2_AssertHostLenDat, FdGt2_AssertMsgDat, FdGt2_AssertFileDat, 0x81);
                FdCrt_MemCopy(host_buf, addr_str, host_len);
                host_buf[host_len] = 0;
                addr_str = host_buf;
            }
            for (digit_cur = colon + 1; *digit_cur; digit_cur++) {
                if (!fd_is_digit(*digit_cur))
                    return 0;
            }
            port_val = FdCrt_Atoi(colon + 1);
            if (port_val < 0 || port_val > 0xffff)
                return 0;
            port = FD_AS_U16(port_val);
        }
        if (addr_str) {
            ip = FdGs_InetAddr(addr_str);
            if (ip == 0xffffffffu) {
                FdHostEnt *he = FdNet_GetHostByName(addr_str);
                if (!he)
                    return 0;
                ip = **he->h_addr_list;
            }
        }
    }
    if (ip_out)
        *ip_out = ip;
    if (port_out)
        *port_out = port;
    return 1;
}
