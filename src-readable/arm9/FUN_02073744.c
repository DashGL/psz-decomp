// FUN_02073744 - readable. matched: src/arm9/FUN_02073744.c
/* Pack and broadcast the local player's network presence packet and reset broadcast cooldown. */
#include <psz_gameplay_v5.h>

void NetPresence_BroadcastSelf(void)
{
    VecFx32 local_pos;
    NetPresencePacket pkt;
    CharSaveProfile *char_save;

    NetPacket_InitHeader(&pkt);
    NetPresence_InitPayload(pkt.payload);
    NetPacket_SetMeta(&pkt, NET_PKT_GROUP_PRESENCE, NET_PKT_SUB_PRESENCE, NET_PKT_SIZE_PRESENCE);
    pkt.peer_slot = -1;
    pkt.peer_slot = NetSession_GetLocalSlot();
    char_save = SaveMgr_GetActiveCharSave(SaveMgr_GetInstance());
    NetProfile_GetLocalPos(&local_pos);
    NetPresence_PackSlot(pkt.payload, NetProfile_GetLocalId(), char_save, &local_pos);
    NetTransport_SendPacket(&pkt);
    g_NetPresenceState.broadcast_cooldown = NET_PRESENCE_COOLDOWN;
}
