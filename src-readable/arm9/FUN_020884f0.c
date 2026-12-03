// FUN_020884f0 - readable. matched: src/arm9/FUN_020884f0.c
/* Partition up to 4 active party HUD slots into two groups, assign left/right/center sides by screen X, and refresh. */
#define G9_USE_ARM_CRT_CLEAR
#include "psz_game_v9.h"

void PartyHud_SortAndRefresh(void)
{
    G9PartyHudSlotObj *groups[G9_HUD_GROUP_COUNT][G9_HUD_GROUP_MAX_ITEMS];
    s32 counts[G9_HUD_GROUP_COUNT];
    s32 slot_idx, grp_idx;
    crt_clear(G9_AS_U8_PTR(counts), 8);
    crt_clear(G9_AS_U8_PTR(groups), 16);
    for (slot_idx = 0; slot_idx < G9_HUD_PARTY_SLOT_COUNT; ++slot_idx) {
        G9PartyHudSlotObj *slot = G9_AS_PARTY_HUD_SLOT(g_G9PartyHudSlots[slot_idx]);
        if (slot) {
            s32 grp = slot->group_idx;
            s32 cnt = counts[grp];
            if (cnt < G9_HUD_GROUP_MAX_ITEMS) {
                groups[grp][cnt] = slot;
                counts[grp] = cnt + 1;
            }
        }
    }
    for (grp_idx = 0; grp_idx < G9_HUD_GROUP_COUNT; ++grp_idx) {
        switch (counts[grp_idx]) {
        case 1: {
            G9PartyHudSlotObj *first = groups[grp_idx][0];
            first->layout_side = 0;
            if (grp_idx == 0 && first->can_center) {
                if (first->actor_id == G9Player_GetLocalActorId())
                    first->layout_side = 2;
                else if (first->visible) {
                    if (first->screen_depth > G9_HUD_DEPTH_THRESHOLD) {
                        if (first->screen_x < 0)
                            first->layout_side = 1;
                    } else if (first->screen_x > 0)
                        first->layout_side = 1;
                }
            }
            break;
        }
        case 2: {
            G9PartyHudSlotObj *first = groups[grp_idx][0];
            G9PartyHudSlotObj *second = groups[grp_idx][1];
            if (first->visible && second->visible) {
                if (first->screen_x < second->screen_x) {
                    first->layout_side = 0;
                    second->layout_side = 1;
                } else {
                    first->layout_side = 1;
                    second->layout_side = 0;
                }
            } else {
                first->layout_side = 0;
                second->layout_side = 1;
            }
            break;
        }
        }
    }
    for (slot_idx = 0; slot_idx < G9_HUD_PARTY_SLOT_COUNT; ++slot_idx)
        if (g_G9PartyHudSlots[slot_idx])
            G9HudSlot_Refresh(g_G9PartyHudSlots[slot_idx]);
}
