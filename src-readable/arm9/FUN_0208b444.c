// FUN_0208b444 - readable. matched: src/arm9/FUN_0208b444.c
/* Render a 48-pixel segmented stat gauge using full 8-pixel bar tiles plus any partial remainder tile. */
#include <psz_ui_v6.h>

void ItemDescPanel_DrawStatGauge(ItemDescPanel *panel, s32 gauge_idx, UiVec2Fx *origin, s32 max_val, s32 cur_val, s32 tag_val)
{
    UiSpriteDesc tile_desc;
    s32 filled_px;
    s32 full_tiles;

    if (max_val < cur_val)
        cur_val = max_val;
    filled_px = (((cur_val << 12) / max_val) * ITEM_GAUGE_FULL_WIDTH) >> 12;
    panel->gauge_tags[gauge_idx] = tag_val;
    full_tiles = filled_px / ITEM_GAUGE_TILE_WIDTH;
    {
        s32 rem_px = filled_px % ITEM_GAUGE_TILE_WIDTH;
        u16 *tile_row;
        s32 tile_idx;

        if (full_tiles == 0 && rem_px == 0 && cur_val > 0)
            rem_px = 1;
        UiV6_ZeroVec16(&tile_desc);
        UiV6_CopyVec2Fx(&tile_desc.pos_x, origin);
        for (tile_idx = 0, tile_row = g_ItemGaugeTileRows[gauge_idx].tiles;
             tile_idx < full_tiles; tile_desc.pos_x += ITEM_GAUGE_TILE_STEP_X) {
            tile_desc.sprite_id = tile_row[ITEM_GAUGE_FULL_TILE_IDX];
            UiV6_DrawSpriteDesc(&tile_desc, panel->sprite_layer);
            tile_idx++;
        }
        if (rem_px) {
            tile_desc.sprite_id = tile_row[rem_px - 1];
            UiV6_DrawSpriteDesc(&tile_desc, panel->sprite_layer);
        }
    }
}
