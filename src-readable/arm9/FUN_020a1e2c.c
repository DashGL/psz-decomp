// FUN_020a1e2c - readable. matched: src/arm9/FUN_020a1e2c.c
/* Draw visited dungeon room tiles (or single boss room icon) and optional floor label on the 5-row minimap HUD. */
#include "psz_game_v8.h"

void MinimapHud_DrawRooms(G8MinimapHudObj *hud)
{
    G8MinimapSpriteDesc boss_desc, room_desc;
    int vis_row, cur_area;
    if (G8Minimap_GetState()->is_boss_map) {
        G8_MINIMAP_DESC_INIT(&boss_desc);
        boss_desc.sprite_id = 2;
        boss_desc.pos_x = 294912;
        vis_row = 2 - (g_G8MinimapScrollRow - 1);
        if (vis_row >= 0 && vis_row < G8_MINIMAP_ROW_COUNT) {
            boss_desc.pos_y = G8_MINIMAP_BASE_Y + G8_MINIMAP_TILE_STEP * vis_row;
            G8Sprite_Draw2D(&boss_desc, hud->sprite_bank);
        }
    } else {
        G8MinimapStateMgr *map_state = G8Minimap_GetState();
        G8MinimapRoomRec *room_rec;
        int room_total, idx, lbl_id;
        cur_area = g_G8StageSessionInfo->sub_area_id;
        room_total = map_state->room_count;
        for (idx = 0; idx < room_total; ++idx) {
            G8MinimapCellInfo *cell;
            room_rec = G8Minimap_GetRoomRec(G8Minimap_GetState(), idx);
            cell = G8StageSession_GetRoomCell(g_G8StageSessionInfo, room_rec->room_id);
            if (cell) {
                G8_MINIMAP_DESC_INIT(&room_desc);
                vis_row = cell->grid_y - (g_G8MinimapScrollRow - 1);
                if (vis_row >= 0 && vis_row < G8_MINIMAP_ROW_COUNT)
                    G8Minimap_DecorateRoom(hud, cell, room_rec, &room_desc, vis_row);
                room_desc.sprite_id = cur_area == room_rec->room_id ? 2 : 0;
                room_desc.pos_x = G8_MINIMAP_TILE_STEP * (cell->grid_x + 1);
                if (vis_row >= 0 && vis_row < G8_MINIMAP_ROW_COUNT) {
                    room_desc.pos_y = G8_MINIMAP_BASE_Y + G8_MINIMAP_TILE_STEP * vis_row;
                    G8Sprite_Draw2D(&room_desc, hud->sprite_bank);
                }
            }
        }
        lbl_id = hud->label_id;
        if (lbl_id != -1)
            G8TextHud_DrawLabel(G8TextHud_GetInstance(), g_G8MinimapLabelPos, 0, 3, lbl_id, -1, -1, 8, 0);
    }
}
