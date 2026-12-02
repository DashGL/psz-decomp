// FUN_02073da4 - readable. matched: src/arm9/FUN_02073da4.c
/* Initialize a 40-byte peer message structure, prepare its footer, and zero the full buffer. */
#include <psz_gameplay_v3.h>

NetPeerMsg40 *NetPeerMsg40_Init(NetPeerMsg40 *msg)
{
    msg->seq_id = 0;
    msg->tail_flag = 0;
    Gp3_NetPeerFooterInit(msg->footer);
    Gp3_MemSetZero(msg, 0, NET_PEER_MSG40_BYTES);
    return msg;
}
