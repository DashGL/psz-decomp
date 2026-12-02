// FUN_0208b3e4 - readable. matched: src/arm9/FUN_0208b3e4.c
/* Render up to seven rarity star sprites across the item detail header (five base plus two rare bonus stars). */
#include <psz_ui_v6.h>

void ItemDescPanel_DrawRarityStars(ItemDescPanel *panel, s32 star_count)
{
    ItemStarFrame star_frame;
    s32 star_idx;

    UiV6_ZeroVec16(&star_frame.sprite_id);
    star_frame.pos_x = g_ItemDescLayout.star_start_x;
    star_frame.pos_y = g_ItemDescLayout.star_start_y;
    for (star_idx = 0; star_idx < ITEM_STAR_TOTAL_COUNT; star_frame.pos_x += ITEM_STAR_STEP_X, star_idx++) {
        if (star_idx < star_count) {
            if (star_idx < ITEM_STAR_BASE_COUNT)
                star_frame.sprite_id = ITEM_STAR_SPRITE_GOLD;
            else
                star_frame.sprite_id = ITEM_STAR_SPRITE_RARE;
        } else if (star_idx < ITEM_STAR_BASE_COUNT)
            star_frame.sprite_id = ITEM_STAR_SPRITE_EMPTY;
        else
            continue;
        UiV6_CopyVec2Fx(star_frame.draw_pos, &star_frame);
        UiV6_DrawSpriteDesc(&star_frame.sprite_id, panel->sprite_layer);
    }
}
