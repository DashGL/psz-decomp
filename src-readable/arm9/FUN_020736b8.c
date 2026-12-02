// FUN_020736b8 - readable. matched: src/arm9/FUN_020736b8.c
/* Throttle local presence broadcasts and clear stale peer presence slots on the host. */
#include <psz_gameplay_v5.h>

void NetPresence_UpdatePeers(void)
{
    s32 local_slot;
    s32 peer_idx;
    s32 cleared_any;

    if (g_NetPresenceStateUnk.broadcast_cooldown) {
        --g_NetPresenceStateUnk.broadcast_cooldown;
        return;
    }
    if (NetPresence_IsReady() == 1) {
        local_slot = NetSession_GetLocalSlot();
        if (local_slot != -1 && NetPresence_IsSlotDirty(&g_NetPresenceSlots[local_slot]) == 1)
            NetPresence_BroadcastSelf();
        if (g_NetPresenceStateUnk.is_host == 1) {
            cleared_any = 0;
            for (peer_idx = 0; peer_idx < NET_MAX_PEERS; peer_idx++) {
                if (local_slot != peer_idx && !NetSession_IsPeerConnected(peer_idx) &&
                    !NetPresence_IsSlotDirty(&g_NetPresenceSlots[peer_idx])) {
                    NetPresence_ClearSlot(&g_NetPresenceSlots[peer_idx]);
                    cleared_any = 1;
                }
            }
            if (cleared_any)
                NetPresence_OnPeersChanged();
        }
    }
}
