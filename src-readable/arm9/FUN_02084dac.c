// FUN_02084dac - readable. matched: src/arm9/FUN_02084dac.c
/* Register a party member profile and equipment slots into an empty party slot (0..3), updating counts and local slot. */
#include "psz_game_v8.h"

int PartyMgr_RegisterMember(G8PartyProfileSrc *profile, void *equip_a, void *equip_b, int slot_idx, int member_type)
{
    if (slot_idx == -1)
        slot_idx = G8Lobby_GetCurrentSlot();
    if (g_G8PartyRegMgr && slot_idx >= 0 && slot_idx < G8_PARTY_SLOT_COUNT) {
        if (g_G8PartyRegMgr->entries[slot_idx].slot_id == -1) {
            G8PartyProfile_Copy(&g_G8PartyRegMgr->entries[slot_idx], profile);
            G8EquipSlot_Assign(g_G8PartyRegMgr->entries[slot_idx].equip_a, equip_a);
            G8EquipSlot_Assign(g_G8PartyRegMgr->entries[slot_idx].equip_b, equip_b);
            g_G8PartyRegMgr->entries[slot_idx].slot_id = slot_idx;
            g_G8PartyRegMgr->entries[slot_idx].member_type = member_type;
            G8PartySubTrack_Reset(g_G8PartyRegMgr->entries[slot_idx].sub_track);
            g_G8PartyRegMgr->stats[slot_idx].coord_x = profile->coord_x;
            g_G8PartyRegMgr->stats[slot_idx].coord_y = profile->coord_y;
            g_G8PartyRegMgr->stats[slot_idx].status = 0;
            if (slot_idx == G8Lobby_GetCurrentSlot())
                g_G8PartyRegMgr->local_slot = slot_idx;
            if (!member_type) {
                g_G8PartyRegMgr->member_count++;
                if (g_G8PartyRegMgr->member_count > g_G8PartyRegMgr->peak_count)
                    g_G8PartyRegMgr->peak_count = g_G8PartyRegMgr->member_count;
            }
            return g_G8PartyRegMgr->entries[slot_idx].slot_id;
        }
    }
    return -1;
}
