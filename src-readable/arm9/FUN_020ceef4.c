// FUN_020ceef4 - readable. matched: src/arm9/FUN_020ceef4.c
/* Expire timed-out pending peer messages, enqueueing failure callbacks for type-0x68 requests. */
#include "psz_upper_v7.h"

void Gpi_CheckPeerMessageTimeouts(GpiConnection **conn_ptr, GpiPeer *peer)
{
    GpiPeerMsgNode *msg_node = peer->msg_first;
    if (!peer)
        return;
    for (; msg_node && msg_node != peer->msg_last; msg_node = msg_node->next) {
        if (msg_node->state != GP_PEER_MSG_STATE_DONE && GsTime_GetCurrentMs() > msg_node->timeout_ms && msg_node->callback) {
            if (msg_node->msg_type == GP_PEER_MSG_TYPE_EXT) {
                s32 *cb_arg = GsMem_Alloc(0x10);
                GpiCallbackSlot cb_slot;
                cb_slot.callback = msg_node->callback;
                cb_slot.user_data = msg_node->user_param;
                cb_arg[1] = 0;
                cb_arg[3] = 0;
                cb_arg[2] = 0;
                cb_arg[0] = peer->profile_id;
                Gpi_AddCallback(conn_ptr, cb_slot, cb_arg, 0, 0);
            }
            Gpi_RemovePeerMsgNode(peer, msg_node);
        }
    }
}
