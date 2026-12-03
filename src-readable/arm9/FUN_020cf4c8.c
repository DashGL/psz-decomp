// FUN_020cf4c8 - readable. matched: src/arm9/FUN_020cf4c8.c
/* Append a message node to the tail of a GPI peer's intrusive singly-linked queue. */
#include "psz_upper_v2.h"

void Gpi_AppendPeerMsgNode(GpiPeer *peer, GpiPeerMsgNode *node)
{
    GpiPeerMsgNode *tail_node;
    GpiPeerMsgNode *head_node;
    if (!peer || !node)
        return;
    if (!peer->msg_head) {
        peer->msg_first = node;
        peer->msg_last = node;
        peer->msg_head = node;
        return;
    }
    tail_node = peer->msg_last;
    head_node = peer->msg_first;
    if (head_node == tail_node) {
        head_node->next = node;
        peer->msg_last = node;
        return;
    }
    tail_node->next = node;
    peer->msg_last = node;
}
