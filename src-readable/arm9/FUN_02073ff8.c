// FUN_02073ff8 - readable. matched: src/arm9/FUN_02073ff8.c
/* Read the remote peer slot index from a PeerSlotTable. */
#include <psz_action_ui.h>

int PeerSlotTable_GetRemoteSlot(PeerSlotTable *peers)
{
    return peers->remote_peer_slot;
}
