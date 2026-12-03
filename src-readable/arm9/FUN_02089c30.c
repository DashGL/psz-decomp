// FUN_02089c30 - readable. matched: src/arm9/FUN_02089c30.c
//
// Draws the Mag inspection pages: page 0 compares ATP/DFP/ATA/MST deltas,
// page 1 displays Mag level and Power/Guard/Hit/Mind stat bars, and page 2
// displays Photon Blast and nature labels.

#include "psz_arm9_final_c.h"

void ItemInspect_DrawMagStats(FcItemInspectPanel *panel)
{
    FcUiItem units[5];
    FcUiRow10 rows;
    FcUiDrawSprite label;
    FcUiItem equipped_wpn, equipped_arm, empty_item;
    int base_vals[4], blank_vals[4], with_vals[4], mag_vals[10];
    FcUiInt5 pb_labels;
    FcUiInt12 nature_labels;
    FcUiDrawSprite small_sprite;
    int pos[2], idx, lang_tbl, glyph_id;
    void *renderer;

    if (!FC_SaveIsReady(FC_SaveGetInstance()) || !panel->equip_ctx)
        return;
    FC_UiDrawZero(&label);
    renderer = FC_FontRendererGet();
    if (!renderer || !panel->equip_ctx)
        return;
    equipped_wpn = *FC_SaveGetWeapon(FC_SaveGetInstance());
    equipped_arm = *FC_SaveGetArmor(FC_SaveGetInstance());
    FC_SaveGetMag(FC_SaveGetInstance());
    FC_EquipReadUnits(panel->equip_ctx, units);
    FC_ItemClearEmpty(&empty_item);
    if (FC_ItemIsEmpty(panel))
        return;

    switch (panel->page_mode) {
    case 0: {
        base_vals[0] = FC_StatCalcAtp(panel->equip_ctx, &equipped_wpn, -1);
        base_vals[1] = FC_StatCalcDfp(panel->equip_ctx, &equipped_arm, -1);
        base_vals[2] = FC_StatCalcAta(panel->equip_ctx, &equipped_wpn, -1);
        base_vals[3] = FC_StatCalcMst(panel->equip_ctx, &equipped_wpn, -1);
        blank_vals[0] = FC_StatCalcAtpWith(panel->equip_ctx, &equipped_wpn, &empty_item, &equipped_arm, units);
        blank_vals[1] = FC_StatCalcDfpWith(panel->equip_ctx, &equipped_wpn, &empty_item, &equipped_arm, units);
        blank_vals[2] = FC_StatCalcAtaWith(panel->equip_ctx, &equipped_wpn, &empty_item, &equipped_arm, units);
        blank_vals[3] = FC_StatCalcMstWith(panel->equip_ctx, &equipped_wpn, &empty_item, &equipped_arm, units);
        with_vals[0] = FC_StatCalcAtpWith(panel->equip_ctx, &equipped_wpn, panel, &equipped_arm, units);
        with_vals[1] = FC_StatCalcDfpWith(panel->equip_ctx, &equipped_wpn, panel, &equipped_arm, units);
        with_vals[2] = FC_StatCalcAtaWith(panel->equip_ctx, &equipped_wpn, panel, &equipped_arm, units);
        with_vals[3] = FC_StatCalcMstWith(panel->equip_ctx, &equipped_wpn, panel, &equipped_arm, units);
        for (idx = 0; idx < 4; idx++) {
            int color;
            label.glyph = FC_VOL_ROW_GLYPH(FC_MagStatRows, idx);
            FC_UiCopyPos2(&label.x, &FC_MagStatRows[idx].x);
            FC_UiDrawSpriteSubmit(&label, panel->icon_sheet);
            pos[1] = label.y + 49152;
            pos[0] = 851968;
            FC_UiDrawZero(&small_sprite);
            small_sprite.glyph = 38;
            FC_UiCopyPos2(&small_sprite.x, pos);
            FC_UiDrawSpriteSubmit(&small_sprite, FC_UiCommonSheetId(FC_UiCommonSheetGet()));
            pos[0] = 720896;
            FC_UiDrawNumber(renderer, pos, 2, 4, base_vals[idx], -1, -1, 8, 0);
            pos[0] = 884736;
            if (panel->unequip_preview) {
                int new_v = blank_vals[idx];
                if (new_v < base_vals[idx])
                    color = 4;
                else if (new_v > base_vals[idx])
                    color = 3;
                else
                    color = 2;
                FC_UiDrawNumber(renderer, pos, FC_AS_U16(color), 4, new_v, -1, -1, 8, 0);
            } else {
                int new_v = with_vals[idx];
                if (new_v < base_vals[idx])
                    color = 4;
                else if (new_v > base_vals[idx])
                    color = 3;
                else
                    color = 2;
                FC_UiDrawNumber(renderer, pos, FC_AS_U16(color), 4, new_v, -1, -1, 8, 0);
            }
        }
        break;
    }
    case 1: {
        int gauge_idx;
        rows = FC_MagGaugeRows;
        mag_vals[0] = FC_MagGetLevel(panel);
        mag_vals[1] = ((panel->item_word1 & FC_AS_INT(0xfe000000)) >> 25) & 0x7f;
        mag_vals[2] = (panel->item_word1 & (0x7f << 18)) >> 18;
        mag_vals[3] = panel->item_word1 & 0xf;
        mag_vals[4] = (panel->item_word1 & (0x7f << 11)) >> 11;
        mag_vals[5] = (panel->item_word2 & (0xf << 20)) >> 20;
        mag_vals[6] = (panel->item_word1 & (0x7f << 4)) >> 4;
        mag_vals[7] = (panel->item_word2 & (0xf << 16)) >> 16;
        mag_vals[8] = (panel->item_word2 & (0x7f << 24)) >> 24;
        mag_vals[9] = (panel->item_word2 & (0xf << 12)) >> 12;
        gauge_idx = 0;
        for (idx = 0; idx < 10; idx++) {
            glyph_id = rows.row[idx].glyph;
            if (!glyph_id) {
                pos[0] = rows.row[idx].x + 8192;
                pos[1] = rows.row[idx].y + 8192;
                FC_UiDrawMagGauge(panel, gauge_idx, pos, 10, mag_vals[idx], mag_vals[idx - 1]);
                gauge_idx++;
            } else {
                pos[0] = 917504;
                pos[1] = rows.row[idx].y;
                FC_UiDrawNumber(renderer, pos, 2, 3, mag_vals[idx], -1, -1, 8, 0);
            }
            label.glyph = glyph_id;
            FC_UiCopyPos2(&label.x, FC_VOL_ROW_XPTR(rows.row, idx));
            FC_UiDrawSpriteSubmit(&label, panel->icon_sheet);
        }
        break;
    }
    case 2: {
        void *strings;
        int total_lv, valid, kind_id, msg_key;
        lang_tbl = FC_HudGetLangTable(FC_HudMgrGetInstance());
        pb_labels = FC_MagPbLabels;
        nature_labels = FC_MagNatureLabels;
        strings = FC_MsgMgrGetInstance();
        if (!strings)
            return;
        total_lv = FC_MagGetLevel(panel);
        valid = 0;
        FC_UiDrawLabelGlyph(93, 720896, 1032192, panel->icon_sheet);
        kind_id = FC_MagGetPhotonBlast(panel);
        if (total_lv >= 10 && kind_id >= 0 && kind_id < 5) {
            msg_key = pb_labels.w[kind_id];
            if (msg_key)
                valid = 1;
        } else
            msg_key = 0;
        if (!panel->text_drawn)
            FC_UiTextBoxDraw(panel->text_box_b, FC_MsgMgrGetEntry(strings, lang_tbl, 3, msg_key), 72, 12, 2);
        FC_UiDrawLabelGlyph(94, 720896, 1126400, panel->icon_sheet);
        kind_id = (panel->item_word2 & (0xf << 8)) >> 8;
        if (total_lv >= 10 && kind_id >= 0 && FC_AS_UINT(kind_id) < 12 && valid == 1)
            msg_key = nature_labels.w[kind_id];
        else
            msg_key = 1;
        if (!panel->text_drawn)
            FC_UiTextBoxDraw(panel->text_box_b, FC_MsgMgrGetEntry(strings, lang_tbl, 3, msg_key), 72, 36, 2);
        panel->text_drawn = 1;
        break;
    }
    }
}
