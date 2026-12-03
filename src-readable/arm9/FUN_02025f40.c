// FUN_02025f40 - readable. matched: src/arm9/FUN_02025f40.c
/* Allocate and initialize a SOCL command packet targeting a socket and handler callback. */
#include "psz_nns_arm_v3.h"

SoclCmdPacket3 *SOCLi_CreateCommandPacket(void *handler, SoclSocket3 *sock, s32 block_flag)
{
    SoclCmdPacket3 *pkt = SOCLi_AllocCommandPacket(block_flag);

    if (pkt) {
        pkt->handler = handler;
        pkt->socket = sock;
        pkt->reply_queue = 0;
        pkt->flag_mode = sock->flag_mode;
        pkt->flag_block = NNS3_S8(block_flag);
    }
    return pkt;
}
