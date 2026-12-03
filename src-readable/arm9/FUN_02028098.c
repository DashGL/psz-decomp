// FUN_02028098 - readable. matched: src/arm9/FUN_02028098.c
/* Receive data from a connected socket without retrieving the sender address. */
#include <psz_nns_arm_v2.h>

s32 SOC_Recv(s32 sock_fd, s32 buf, s32 len, s32 flags)
{
    return SOCL_ReadFromEx(sock_fd, buf, len, 0, 0, flags);
}
