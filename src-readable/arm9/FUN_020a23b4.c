// FUN_020a23b4 - readable. matched: src/arm9/FUN_020a23b4.c
/* Draw non-local party member icons and the active quest event marker onto the 5-row dungeon minimap HUD. */
#include "psz_game_v8.h"

#pragma always_inline on

#ifdef __cplusplus
extern "C" {
#endif

void MinimapHud_DrawPartyAndEvt(void *unused_ctx, G8MinimapSpriteDesc *desc, int player_bank, int marker_bank)
{
    int drawn_count = 0;
    int member_id, local_id, slot_idx, vis_row;
    G8PaletteOwner *member_actor;
    s8 *member_state;
    if (G8Party_GetMemberCount()) {
        local_id = G8LocalPlayer_GetId();
        for (slot_idx = 0; slot_idx < G8_PARTY_SLOT_COUNT; ++slot_idx) {
            if (G8Party_GetMemberKind(slot_idx) == 3)
                continue;
            member_actor = G8_AS_PALETTE_OWNER(G8PartyActor_FindById(slot_idx));
            if (!member_actor)
                continue;
            member_id = member_actor->actor_id;
            if (member_id == local_id)
                continue;
            member_state = G8Party_GetMemberState(member_id);
            if (!member_state || !G8_IsZeroState(member_state))
                continue;
            desc->sprite_id = g_G8MinimapPartyIcons[member_id];
            G8Minimap_CopyBasePos(&desc->pos_x, g_G8MinimapPartyBasePos);
            desc->pos_x += 221184 + 28672 * g_G8MinimapPartyOffsets[drawn_count * 2];
            vis_row = 2 - (g_G8MinimapScrollRow_Unk - 1);
            if (vis_row >= 0 && vis_row < G8_MINIMAP_ROW_COUNT) {
                desc->pos_y += G8_MINIMAP_TILE_STEP * vis_row + 28672 * g_G8MinimapPartyOffsets[drawn_count * 2 + 1];
                G8Sprite_Draw2D(desc, player_bank);
            }
            ++drawn_count;
        }
    }
    if (G8_HasMapEvent()) {
        desc->sprite_id = 40;
        G8Minimap_CopyBasePos(&desc->pos_x, g_G8MinimapEventBasePos);
        desc->pos_x += 258048;
        vis_row = 2 - (g_G8MinimapScrollRow_Unk - 1);
        if (vis_row >= 0 && vis_row < G8_MINIMAP_ROW_COUNT) {
            desc->pos_y += G8_MINIMAP_TILE_STEP * vis_row + 36864;
            G8Sprite_Draw2D(desc, marker_bank);
        }
    }
}

#ifdef __cplusplus
}
#endif
