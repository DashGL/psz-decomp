// FUN_020a1f50 - readable. matched: src/arm9/FUN_020a1f50.c
/* Draw directional corridor connector arrows for every visited room within the visible 5-row dungeon minimap window. */
#include "psz_game_v8.h"

void MinimapHud_DrawCorridors(G8MinimapHudObj *hud)
{
    int room_total, room_idx, exit_idx, vis_row;
    G8MinimapRoomRec *room_rec;
    G8MinimapCellInfo *cell;
    if (G8Minimap_GetState()->is_boss_map)
        return;
    {
        int exit_count;
        G8MinimapSpriteDesc arrow_desc;
        room_total = G8Minimap_GetState()->room_count;
        G8_MINIMAP_DESC_INIT(&arrow_desc);
        for (room_idx = 0; room_idx < room_total; ++room_idx) {
            room_rec = G8Minimap_GetRoomRec(G8Minimap_GetState(), room_idx);
            cell = G8StageSession_GetRoomCell(g_G8ActiveSessionPtr, room_rec->room_id);
            if (cell) {
                G8Minimap_ResetArrowDesc(&arrow_desc);
                exit_count = room_rec->exit_count;
                for (exit_idx = 0; exit_idx < exit_count; ++exit_idx) {
                    arrow_desc.angle = room_rec->exit_angles[exit_idx];
                    if (!arrow_desc.angle)
                        G8Minimap_CopyBasePos(&arrow_desc.pos_x, g_G8MinimapArrowBaseA);
                    else if (arrow_desc.angle == 16384) {
                        G8Minimap_CopyBasePos(&arrow_desc.pos_x, g_G8MinimapArrowBaseB);
                        arrow_desc.pos_x += 69632;
                    } else if (arrow_desc.angle == 32768) {
                        G8Minimap_CopyBasePos(&arrow_desc.pos_x, g_G8MinimapArrowBaseA);
                        arrow_desc.pos_x -= FX32_ONE;
                        arrow_desc.pos_y += 69632;
                    } else {
                        G8Minimap_CopyBasePos(&arrow_desc.pos_x, g_G8MinimapArrowBaseB);
                        arrow_desc.pos_y -= FX32_ONE;
                    }
                    arrow_desc.sprite_id = 3;
                    arrow_desc.pos_x += G8_MINIMAP_TILE_STEP * cell->grid_x;
                    vis_row = cell->grid_y - (g_G8MinimapScrollRow_Unk - 1);
                    if (vis_row >= 0 && vis_row < G8_MINIMAP_ROW_COUNT) {
                        arrow_desc.pos_y += G8_MINIMAP_TILE_STEP * vis_row;
                        if (arrow_desc.angle)
                            G8Sprite_DrawRotated2D(&arrow_desc,
                                                   G8SoundBank_GetSpriteRes(G8SoundBankMgr_Get(), hud->sprite_bank));
                        else
                            G8Sprite_Draw2D(&arrow_desc, hud->sprite_bank);
                    }
                }
            }
        }
    }
}
