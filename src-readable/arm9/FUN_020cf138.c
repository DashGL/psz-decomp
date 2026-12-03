// FUN_020cf138 - readable. matched: src/arm9/FUN_020cf138.c
/* Allocate and initialize a new GpiPeer node with message array and timeout, prepending it to the list. */
#include "psz_upper_v7.h"

GpiPeer *Gpi_AddPeer(GpiConnection **conn_ptr, s32 profile_id, s32 initiated)
{
    GpiConnection *conn = *conn_ptr;
    GpiPeer *new_peer = GsMem_Alloc(GP_PEER_STRUCT_SIZE);
    if (!new_peer)
        return 0;
    Upper7_MemSet(new_peer, 0, GP_PEER_STRUCT_SIZE);
    new_peer->state = GP_PEER_STATE_NONE;
    new_peer->initiated = initiated;
    new_peer->profile_id = profile_id;
    new_peer->timeout_sec = GsTime_GetCurrentSec(0) + GP_PEER_TIMEOUT_SEC;
    new_peer->next = conn->peer_list;
    new_peer->messages = GsArray_New(GP_PEER_MSG_ELEM_SIZE, 0, UPPER7_FN_TO_VOIDPTR(Gpi_FreePeerMsgPtr));
    conn->peer_list = new_peer;
    new_peer->msg_first = 0;
    new_peer->msg_last = 0;
    new_peer->msg_head = 0;
    return new_peer;
}
