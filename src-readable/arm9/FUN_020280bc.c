// FUN_020280bc - readable. matched: src/arm9/FUN_020280bc.c
/* Receive data from a socket and write the peer address and port in network byte order. */
#include <psz_nns_arm_v2.h>

s32 SOC_RecvFrom(s32 sock_fd, s32 buf, s32 len, s32 flags, void *from_addr)
{
    u32 host_ip;
    u16 host_port;
    s32 bytes_read = SOCL_ReadFromEx(sock_fd, buf, len, &host_port, &host_ip, flags);

    if (bytes_read < 0 || !from_addr)
        return bytes_read;
    NNS2_SOCKADDR_PTR(from_addr)->port = NNS2_SWAP16(host_port);
    NNS2_SOCKADDR_PTR(from_addr)->addr = NNS2_SWAP32(host_ip);
    return bytes_read;
}
