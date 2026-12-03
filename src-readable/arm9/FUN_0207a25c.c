// FUN_0207a25c - readable. matched: src/arm9/FUN_0207a25c.c
/* Query up to 5 palette entries for the local player's sub-actor, cache them globally, and send a sync packet. */
#include "psz_game_v8.h"

void PlayerPalette_Broadcast(int sub_slot)
{
    G8PaletteActor *sub_actor = 0;
    G8PaletteOwner *owner = g_G8LocalPaletteOwner;
    int actor_id = -1;
    int entry_count, idx;
    int query_buf[17];
    G8PaletteSyncPacket pkt;
    if (owner) {
        sub_actor = G8Player_GetSubActor(owner, sub_slot);
        actor_id = owner->actor_id;
    }
    if (!sub_actor || actor_id == -1)
        return;
    {
        int raw_count = sub_actor->entry_count;
        entry_count = 5;
        if (raw_count < 5)
            entry_count = raw_count;
    }
    for (idx = 0; idx < 5; idx++) {
        if (idx < entry_count) {
            if (G8PaletteActor_QueryEntry(sub_actor, G8_AS_U8(idx), query_buf)) {
                g_G8PaletteEntryIds[actor_id][idx] = query_buf[16];
                g_G8PaletteEntryFlags[actor_id][idx] = query_buf[12];
            }
        } else {
            g_G8PaletteEntryIds[actor_id][idx] = -1;
            g_G8PaletteEntryFlags[actor_id][idx] = 0;
        }
    }
    pkt.pkt_type = 1;
    pkt.b1 = 0;
    pkt.group = 0;
    pkt.sub_id = 0;
    pkt.actor_id = -1;
    crt_clear(G8_AS_U8_PTR(pkt.entries), sizeof(pkt.entries));
    crt_clear(pkt.flags, sizeof(pkt.flags));
    pkt.group = 3;
    pkt.sub_id = 5;
    pkt.pkt_type = 9;
    for (idx = 0; idx < 5; idx++) {
        pkt.entries[idx] = -1;
        pkt.flags[idx] = 0;
    }
    pkt.actor_id = actor_id;
    for (idx = 0; idx < 5; idx++) {
        pkt.entries[idx] = g_G8PaletteEntryIds[actor_id][idx];
        pkt.flags[idx] = g_G8PaletteEntryFlags[actor_id][idx];
    }
    G8NetPacket_Send(&pkt);
}
