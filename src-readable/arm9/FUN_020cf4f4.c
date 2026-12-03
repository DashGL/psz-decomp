// FUN_020cf4f4 - readable. matched: src/arm9/FUN_020cf4f4.c
/* Unlink and free a tracked peer message node from a GpiPeer singly-linked message list. */
#include "psz_upper_v7.h"

void Gpi_RemovePeerMsgNode(GpiPeer *peer, GpiPeerMsgNode *target_node)
{
    GpiPeerMsgNode *prev_node;
    GpiPeerMsgNode *next_node;
    if (!peer || !target_node || !peer->msg_head)
        return;
    prev_node = peer->msg_first;
    if (prev_node == peer->msg_last && prev_node == target_node) {
        next_node = target_node->next;
        peer->msg_last = next_node;
        peer->msg_first = next_node;
        peer->msg_head = next_node;
    } else if (prev_node == target_node) {
        next_node = prev_node->next;
        peer->msg_first = next_node;
        peer->msg_head = next_node;
    } else {
        for (next_node = prev_node->next; next_node != target_node; prev_node = next_node, next_node = next_node->next) {
            if (!next_node)
                return;
        }
        prev_node->next = target_node->next;
    }
    GsMem_Free(target_node);
}
