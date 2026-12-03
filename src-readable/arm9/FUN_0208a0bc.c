// FUN_0208a0bc - readable. matched: src/arm9/FUN_0208a0bc.c
//
// Draws the armor/frame inspection pages: page 0 compares DFP, EVP, bonus
// stat, slot count, required level, class icons, and rarity; page 1 compares
// elemental resistances.

#include "psz_arm9_final_c.h"

#define ARMOR_DRAW_NUM(v, col, digits) FC_UiDrawNumber(renderer, pos, (col), (digits), (v), -1, -1, 8, 0)
#define ARMOR_DRAW_GLYPH(obj, id) do { \
    FC_UiDrawZero(&(obj)); \
    (obj).glyph = (id); \
    FC_UiCopyPos2(&(obj).x, pos); \
    FC_UiDrawSpriteSubmit(&(obj), FC_UiCommonSheetId(FC_UiCommonSheetGet())); \
} while (0)

void ItemInspect_DrawArmorStats(FcItemInspectPanel *panel)
{
    FcUiItem units[5], none_units[5];
    FcUiDrawSprite label;
    FcUiItem equipped_wpn, equipped_arm, equipped_mag, empty_item;
    FcUiRow5 rows;
    FcUiInt5 res_ids;
    FcUiRow5 res_rows;
    FcUiDrawSprite small0, small1, small2, small3, small4, small5, small6, small7;
    int pos[2];
    FcItemKey head;
    void *renderer;
    FcPlayerSaveView *player = 0;
    FcArmorDef *armor_def;
    int idx, is_same, base_val, new_val, color;

    FC_UiDrawZero(&label);
    renderer = FC_FontRendererGet();
    if (!renderer || !panel->equip_ctx || !FC_SaveIsReady(FC_SaveGetInstance()))
        return;

    player = FC_SaveGetPlayer(FC_SaveGetInstance());
    equipped_wpn = *FC_SaveGetWeapon(FC_SaveGetInstance());
    equipped_arm = *FC_SaveGetArmor(FC_SaveGetInstance());
    equipped_mag = *FC_SaveGetMag(FC_SaveGetInstance());
    FC_EquipReadUnits(panel->equip_ctx, units);
    FC_ItemClearEmpty(&empty_item);
    for (idx = 0; idx < 5; idx++)
        FC_ItemClearEmpty(&none_units[idx]);

    head = panel->item_key;
    armor_def = FC_ArmorDefFind(&head);
    if (!armor_def)
        return;

    if (!panel->unequip_preview && FC_ItemEquals(panel, &equipped_arm))
        is_same = 1;
    else
        is_same = 0;

    switch (panel->page_mode) {
    case 0:
        rows = FC_ArmorStatRows;
        for (idx = 0; idx < sizeof(rows.row) / sizeof(rows.row[0]); idx++) {
            label.glyph = FC_VOL_ROW_GLYPH(rows.row, idx);
            FC_UiCopyPos2(&label.x, &rows.row[idx].x);
            FC_UiDrawSpriteSubmit(&label, panel->icon_sheet);
        }

        base_val = FC_StatCalcDfp(panel->equip_ctx, &equipped_arm, -1);
        if (is_same)
            new_val = base_val;
        else if (panel->unequip_preview)
            new_val = FC_StatCalcDfpWith(panel->equip_ctx, &equipped_wpn, &equipped_mag, &empty_item, none_units);
        else
            new_val = FC_StatCalcDfpWith(panel->equip_ctx, &equipped_wpn, &equipped_mag, panel, none_units);
        pos[0] = 720896;
        pos[1] = rows.row[0].y + 49152;
        ARMOR_DRAW_NUM(base_val, 2, 4);
        pos[0] = 851968;
        ARMOR_DRAW_GLYPH(small0, 38);
        pos[0] = 884736;
        if (new_val < base_val)
            color = 4;
        else if (new_val > base_val)
            color = 3;
        else
            color = 2;
        ARMOR_DRAW_NUM(new_val, FC_AS_U16(color), 4);

        base_val = FC_StatCalcEvp(panel->equip_ctx, &equipped_arm, -1);
        if (is_same)
            new_val = base_val;
        else if (panel->unequip_preview)
            new_val = FC_StatCalcEvpWith(panel->equip_ctx, &equipped_wpn, &equipped_mag, &empty_item, none_units);
        else
            new_val = FC_StatCalcEvpWith(panel->equip_ctx, &equipped_wpn, &equipped_mag, panel, none_units);
        pos[0] = 720896;
        pos[1] = 1175552;
        ARMOR_DRAW_NUM(base_val, 2, 4);
        pos[0] = 851968;
        ARMOR_DRAW_GLYPH(small1, 38);
        pos[0] = 884736;
        if (new_val < base_val)
            color = 4;
        else if (new_val > base_val)
            color = 3;
        else
            color = 2;
        ARMOR_DRAW_NUM(new_val, FC_AS_U16(color), 4);

        switch (armor_def->kind) {
        case 1:
            base_val = FC_StatCalcAtp(panel->equip_ctx, &equipped_wpn, -1);
            if (is_same)
                new_val = base_val;
            else if (panel->unequip_preview)
                new_val = FC_StatCalcAtpWith(panel->equip_ctx, &equipped_wpn, &equipped_mag, &empty_item, none_units);
            else
                new_val = FC_StatCalcAtpWith(panel->equip_ctx, &equipped_wpn, &equipped_mag, panel, none_units);
            FC_UiDrawLabelGlyph(47, 720896, 1224704, panel->icon_sheet);
            pos[0] = 720896;
            pos[1] = 1273856;
            ARMOR_DRAW_NUM(base_val, 2, 4);
            pos[0] = 851968;
            ARMOR_DRAW_GLYPH(small2, 38);
            pos[0] = 884736;
            if (new_val < base_val)
                color = 4;
            else if (new_val > base_val)
                color = 3;
            else
                color = 2;
            ARMOR_DRAW_NUM(new_val, FC_AS_U16(color), 4);
            break;
        case 4:
            base_val = FC_StatCalcAta(panel->equip_ctx, &equipped_wpn, -1);
            if (is_same)
                new_val = base_val;
            else if (panel->unequip_preview)
                new_val = FC_StatCalcAtaWith(panel->equip_ctx, &equipped_wpn, &equipped_mag, &empty_item, none_units);
            else
                new_val = FC_StatCalcAtaWith(panel->equip_ctx, &equipped_wpn, &equipped_mag, panel, none_units);
            FC_UiDrawLabelGlyph(37, 720896, 1224704, panel->icon_sheet);
            pos[0] = 720896;
            pos[1] = 1273856;
            ARMOR_DRAW_NUM(base_val, 2, 4);
            pos[0] = 851968;
            ARMOR_DRAW_GLYPH(small3, 38);
            pos[0] = 884736;
            if (new_val < base_val)
                color = 4;
            else if (new_val > base_val)
                color = 3;
            else
                color = 2;
            ARMOR_DRAW_NUM(new_val, FC_AS_U16(color), 4);
            break;
        case 5:
            base_val = FC_StatCalcMst(panel->equip_ctx, &equipped_wpn, -1);
            if (is_same)
                new_val = base_val;
            else if (panel->unequip_preview)
                new_val = FC_StatCalcMstWith(panel->equip_ctx, &equipped_wpn, &equipped_mag, &empty_item, none_units);
            else
                new_val = FC_StatCalcMstWith(panel->equip_ctx, &equipped_wpn, &equipped_mag, panel, none_units);
            FC_UiDrawLabelGlyph(51, 720896, 1224704, panel->icon_sheet);
            pos[0] = 720896;
            pos[1] = 1273856;
            ARMOR_DRAW_NUM(base_val, 2, 4);
            pos[0] = 851968;
            ARMOR_DRAW_GLYPH(small4, 38);
            pos[0] = 884736;
            if (new_val < base_val)
                color = 4;
            else if (new_val > base_val)
                color = 3;
            else
                color = 2;
            ARMOR_DRAW_NUM(new_val, FC_AS_U16(color), 4);
            break;
        }

        pos[0] = 983040;
        pos[1] = 1323008;
        ARMOR_DRAW_NUM((panel->item_word1 & (7 << 22)) >> 22, 2, 1);

        pos[0] = 917504;
        pos[1] = 1372160;
        new_val = armor_def->req_lv;
        {
            int met = !(new_val > player->level);
            if (met == 1)
                color = 2;
            else
                color = 4;
            ARMOR_DRAW_NUM(new_val, color, 3);
        }

        FC_UiDrawClassIcons(panel);
        FC_UiDrawRarityStars(panel, armor_def->rank + 1);
        break;
    case 1:
        res_ids = FC_ArmorResIds;
        res_rows = FC_ArmorResRows;
        for (idx = 0; idx < sizeof(rows.row) / sizeof(rows.row[0]); idx++) {
            int res_key = res_ids.w[idx];
            int row_y, row_x;
            base_val = FC_StatCalcResist(panel->equip_ctx, &equipped_arm, res_key);
            if (panel->unequip_preview)
                new_val = 0;
            else
                new_val = FC_StatCalcResist(panel->equip_ctx, panel, res_key);
            row_y = res_rows.row[idx].y;
            row_x = res_rows.row[idx].x;
            FC_UiDrawLabelGlyph(res_rows.row[idx].glyph, row_x + 40960, row_y, panel->icon_sheet);
            FC_UiDrawLabelGlyph(73, row_x, row_y, panel->icon_sheet);
            pos[0] = 851968;
            pos[1] = row_y + 49152;
            ARMOR_DRAW_GLYPH(small5, 38);
            pos[0] = 720896;
            ARMOR_DRAW_NUM(base_val, 2, 2);
            pos[0] = 786432;
            ARMOR_DRAW_GLYPH(small6, 2);
            pos[0] = 917504;
            if (new_val < base_val)
                color = 4;
            else if (new_val > base_val)
                color = 3;
            else
                color = 2;
            ARMOR_DRAW_NUM(new_val, FC_AS_U16(color), 2);
            pos[0] = 983040;
            ARMOR_DRAW_GLYPH(small7, 2);
        }
        break;
    }
}
