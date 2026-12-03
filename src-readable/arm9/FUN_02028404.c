// FUN_02028404 - readable. matched: src/arm9/FUN_02028404.c
/* Query or update a socket's non-blocking flag via F_GETFL and F_SETFL commands. */
#include <psz_nns_arm_v2.h>

s32 SOC_Fcntl(SoclSocket *sock, u32 cmd, u32 flags)
{
    if (!sock)
        return SOC_EINVAL;
    switch (cmd) {
    case SOC_F_GETFL:
        return NNS2_SOC_FCNTL_FLAG_VAL(sock->flag_block == SOCL_FLAGBLOCK_BLOCK);
    case SOC_F_SETFL:
        if (flags & SOC_O_NONBLOCK)
            sock->flag_block = SOCL_FLAGBLOCK_NOBLOCK;
        else
            sock->flag_block = SOCL_FLAGBLOCK_BLOCK;
        break;
    }
    return 0;
}
