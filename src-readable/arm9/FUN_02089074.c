// FUN_02089074 - readable. matched: src/arm9/FUN_02089074.c
//
// Draws the weapon inspection stats page: ATP/MST and ATA comparison deltas,
// weapon special/elemental bonus row, required player level, class equip
// icons, and rarity stars.

#include "psz_arm9_final_c.h"

void ItemInspect_DrawWeaponStats(FcItemInspectPanel *panel)
{
    FcUiItem units[5], equipped_wpn, equipped_arm, equipped_mag, empty_item;
    FcUiDrawSprite draw;
    FcUiRow row1, row2;
    FcUiDrawSprite small2, small3;
    FcUiPos pos, left, mid, right, mid2, pos2, pos3;
    FcItemKey head;
    void *renderer;
    FcPlayerSaveView *player;
    int extra_base, extra_val, offset;
    int base, val, color, mode, glyph, kind;
    FcWeaponDef *weapon_def;
    int flag;

    renderer = FC_FontRendererGet();
    if (!renderer || !FC_SaveIsReady(FC_SaveGetInstance()) || !panel->equip_ctx)
        return;

    player = FC_SaveGetPlayer(FC_SaveGetInstance());
    equipped_wpn = *FC_SaveGetWeapon(FC_SaveGetInstance());
    equipped_arm = *FC_SaveGetArmor(FC_SaveGetInstance());
    equipped_mag = *FC_SaveGetMag(FC_SaveGetInstance());
    FC_EquipReadUnits(panel->equip_ctx, units);
    FC_ItemClearEmpty(&empty_item);
    if (!panel->equip_ctx)
        return;

    FC_UiDrawZero(&draw);
    if (!panel->text_drawn) {
        FC_UiTextBoxClear(panel->text_box_a, 0);
        FC_UiTextBoxClear(panel->text_box_b, 0);
        FC_UiDrawLocalizedStr(panel, 8, panel->item_key.bytes[1] - 1, 0, 0, 0);
        panel->text_drawn = 1;
    }

    left = FC_POS_AT(FC_UiCoordTable, 27);
    FC_VOL_STORE_POS(mid, FC_POS_AT(FC_UiCoordTable, 45));
    right = FC_POS_AT(FC_UiCoordTable, 41);

    if (FC_AS_INT(panel->item_key.bytes[1]) >= 14 && FC_AS_INT(panel->item_key.bytes[1]) <= 16)
        flag = 1;
    else
        flag = 0;
    if (flag) {
        base = FC_StatCalcMst(panel->equip_ctx, &equipped_wpn, -1);
        val = FC_StatCalcMst(panel->equip_ctx, panel, -1);
        if (panel->unequip_preview)
            val = FC_StatCalcMstWith(panel->equip_ctx, &empty_item, &equipped_mag, &equipped_arm, units);
        FC_UiDrawLabelGlyph(51, 720896, 1077248, panel->icon_sheet);
        FC_UiDrawNumber(renderer, &left, 2, 4, base, -1, -1, 8, 0);
        FC_UiDrawArrow(FC_UiCommonSheetGet(), &mid);
        if (val < base)
            color = 4;
        else if (val > base)
            color = 3;
        else
            color = 2;
        FC_UiDrawNumber(renderer, &right, FC_AS_U16(color), 4, val, -1, -1, 8, 0);
    } else {
        base = FC_StatCalcAtp(panel->equip_ctx, &equipped_wpn, -1);
        val = FC_StatCalcAtp(panel->equip_ctx, panel, -1);
        if (panel->unequip_preview)
            val = FC_StatCalcAtpWith(panel->equip_ctx, &empty_item, &equipped_mag, &equipped_arm, units);
        FC_UiDrawLabelGlyph(47, 720896, 1077248, panel->icon_sheet);
        FC_UiDrawNumber(renderer, &left, 2, 4, base, -1, -1, 8, 0);
        FC_UiDrawArrow(FC_UiCommonSheetGet(), &mid);
        if (val < base)
            color = 4;
        else if (val > base)
            color = 3;
        else
            color = 2;
        FC_UiDrawNumber(renderer, &right, FC_AS_U16(color), 4, val, -1, -1, 8, 0);
    }

    FC_UiDrawLabelGlyph(50, 720896, 1175552, panel->icon_sheet);
    base = FC_StatCalcAta(panel->equip_ctx, &equipped_wpn, -1);
    pos.x = 720896;
    pos.y = 1224704;
    FC_UiDrawNumber(renderer, &pos, 2, 4, base, -1, -1, 8, 0);
    pos.x = 851968;
    FC_UiDrawArrow(FC_UiCommonSheetGet(), &pos);
    val = FC_StatCalcAta(panel->equip_ctx, panel, -1);
    if (panel->unequip_preview)
        val = FC_StatCalcAtaWith(panel->equip_ctx, &empty_item, &equipped_mag, &equipped_arm, units);
    pos.x = 884736;
    if (val < base)
        color = 4;
    else if (val > base)
        color = 3;
    else
        color = 2;
    FC_UiDrawNumber(renderer, &pos, FC_AS_U16(color), 4, val, -1, -1, 8, 0);

    mode = 0;
    glyph = 255;
    extra_base = 0;
    extra_val = 0;
    offset = 0;
    head = panel->item_key;
    weapon_def = FC_WeaponDefFind(&head);
    if (weapon_def) {
        kind = weapon_def->kind;
        switch (kind) {
        case 2:
            mode = 1;
            glyph = 48;
            extra_base = FC_StatCalcDfp(panel->equip_ctx, &equipped_arm, -1);
            if (panel->unequip_preview)
                extra_val = FC_StatCalcDfpWith(panel->equip_ctx, &empty_item, &equipped_mag, &equipped_arm, units);
            else
                extra_val = FC_StatCalcDfp(panel->equip_ctx, panel, -1);
            break;
        case 3:
            mode = 1;
            glyph = 49;
            extra_base = FC_StatCalcEvp(panel->equip_ctx, &equipped_arm, -1);
            if (panel->unequip_preview)
                extra_val = FC_StatCalcEvpWith(panel->equip_ctx, &empty_item, &equipped_mag, &equipped_arm, units);
            else
                extra_val = FC_StatCalcEvpWith(panel->equip_ctx, panel, &equipped_mag, &equipped_arm, units);
            break;
        case 5:
            mode = 1;
            glyph = 51;
            extra_base = FC_StatCalcMst(panel->equip_ctx, &equipped_wpn, -1);
            if (panel->unequip_preview)
                extra_val = FC_StatCalcMstWith(panel->equip_ctx, &empty_item, &equipped_mag, &equipped_arm, units);
            else
                extra_val = FC_StatCalcMst(panel->equip_ctx, panel, -1);
            break;
        case 6:
            mode = 2;
            glyph = 64;
            extra_base = FC_WeaponBonusCalc(kind, weapon_def->special_param);
            offset = 102400;
            break;
        case 7:
            mode = 2;
            glyph = 65;
            extra_base = FC_WeaponBonusCalc(kind, weapon_def->special_param);
            offset = 81920;
            break;
        case 8:
            mode = 2;
            glyph = 66;
            extra_base = FC_WeaponBonusCalc(kind, weapon_def->special_param);
            offset = 163840;
            break;
        case 9:
            mode = 2;
            glyph = 67;
            extra_base = FC_WeaponBonusCalc(kind, weapon_def->special_param);
            offset = 122880;
            break;
        case 10:
            mode = 2;
            glyph = 68;
            extra_base = FC_WeaponBonusCalc(kind, weapon_def->special_param);
            offset = 102400;
            break;
        case 41:
            mode = 3;
            extra_base = FC_WeaponBonusCalc(kind, weapon_def->special_param);
            break;
        case 42:
            mode = 3;
            extra_base = FC_WeaponBonusCalc(kind, weapon_def->special_param);
            break;
        case 43:
            mode = 3;
            extra_base = FC_WeaponBonusCalc(kind, weapon_def->special_param);
            break;
        }

        switch (mode) {
        case 1:
            FC_UiDrawLabelGlyph(glyph, 720896, 1273856, panel->icon_sheet);
            FC_UiDrawNumberXY(renderer, 720896, 1323008, 2, 4, extra_base, 0);
            FC_VOL_STORE_POS(mid2, FC_POS_AT(FC_UiCoordTable, 31));
            FC_UiDrawArrow(FC_UiCommonSheetGet(), &mid2);
            if (extra_val < extra_base)
                color = 4;
            else if (extra_val > extra_base)
                color = 3;
            else
                color = 2;
            FC_UiDrawNumberXY(renderer, 884736, 1323008, FC_AS_U16(color), 4, extra_val, 0);
            break;
        case 2:
            FC_UiDrawLabelGlyph(glyph, 720896, 1273856, panel->icon_sheet);
            FC_UiDrawLabelGlyph(74, 720896 + offset, 1273856, panel->icon_sheet);
            FC_UiDrawNumberXY(renderer, 884736, 1323008, 2, 3, extra_base, 0);
            pos2 = FC_POS_AT(FC_UiCoordTable, 35);
            FC_UiDrawZero(&small2);
            small2.glyph = 2;
            FC_UiCopyPos2(&small2.x, &pos2);
            FC_UiDrawSpriteSubmit(&small2, FC_UiCommonSheetId(FC_UiCommonSheetGet()));
            break;
        case 3:
            FC_UiDrawLabelGlyph(71, 720896, 1273856, panel->icon_sheet);
            FC_UiDrawLabelGlyph(72, 884736, 1273856, panel->icon_sheet);
            FC_UiDrawNumberXY(renderer, 884736, 1323008, 2, 3, extra_base, 0);
            pos3 = FC_POS_AT(FC_UiCoordTable, 47);
            FC_UiDrawZero(&small3);
            small3.glyph = 2;
            FC_UiCopyPos2(&small3.x, &pos3);
            FC_UiDrawSpriteSubmit(&small3, FC_UiCommonSheetId(FC_UiCommonSheetGet()));
            break;
        }
    }

    if (weapon_def) {
        row1 = FC_WeaponReqRow1;
        row2 = FC_WeaponReqRow2;
        draw.glyph = row1.glyph;
        FC_UiCopyPos2(&draw.x, &row1.x);
        FC_UiDrawSpriteSubmit(&draw, panel->icon_sheet);
        draw.glyph = row2.glyph;
        FC_UiCopyPos2(&draw.x, &row2.x);
        FC_UiDrawSpriteSubmit(&draw, panel->icon_sheet);
        pos.x = 917504;
        pos.y = 1372160;
        val = weapon_def->req_lv;
        flag = !(val > player->level);
        if (flag == 1)
            color = 2;
        else
            color = 4;
        FC_UiDrawNumber(renderer, &pos, color, 3, val, -1, -1, 8, 0);
    }

    FC_UiDrawClassIcons(panel);
    if (weapon_def)
        FC_UiDrawRarityStars(panel, (weapon_def->rarity_bits >> 11) + 1);
}
