// FUN_02089728 - readable. matched: src/arm9/FUN_02089728.c
//
// Draws the five weapon attribute-percentage comparisons (Native, A.Beast,
// Machine, Dark, Hit) with directional arrows, percent marks, and delta colors.

#include "psz_arm9_final_c.h"

void ItemInspect_DrawWeaponElems(FcItemInspectPanel *panel)
{
    FcUiRow5 labels;
    FcUiInt5 indices;
    FcUiItem equipped_wpn;
    FcUiDrawSprite label, separator, left_mark, right_mark;
    int pos[2], row_idx, attr_idx, old_val, new_val, color;
    void *font;

    labels = FC_ElemLabelsTable;
    indices = FC_ElemIndicesTable;
    if (!FC_SaveIsReady(FC_SaveGetInstance()))
        return;
    equipped_wpn = *FC_SaveGetWeapon(FC_SaveGetInstance());
    FC_UiDrawZero(&label);
    font = FC_FontRendererGet();
    font = FC_VOL_TOUCH_PTR(font);
    for (row_idx = 0; row_idx < 5; row_idx++) {
        label.glyph = FC_VOL_ROW_GLYPH(labels.row, row_idx);
        FC_UiCopyPos2(&label.x, &labels.row[row_idx].x);
        FC_UiDrawSpriteSubmit(&label, panel->icon_sheet);
        pos[0] = 851968;
        pos[1] = label.y + 49152;
        FC_UiDrawZero(&separator);
        separator.glyph = 38;
        FC_UiCopyPos2(&separator.x, pos);
        FC_UiDrawSpriteSubmit(&separator, FC_UiCommonSheetId(FC_UiCommonSheetGet()));
        attr_idx = indices.w[row_idx];
        old_val = FC_WeaponGetElemPct(&equipped_wpn, attr_idx);
        new_val = FC_WeaponGetElemPct(panel, attr_idx);
        if (panel->unequip_preview)
            new_val = 0;
        if (FC_VOL_INT_AT(indices.w, row_idx) != 5) {
            pos[0] = 753664;
            FC_UiDrawNumber(font, pos, 2, 2, old_val, -1, -1, 8, 0);
            pos[0] = 819200;
            FC_UiDrawZero(&left_mark);
            left_mark.glyph = 2;
            FC_UiCopyPos2(&left_mark.x, pos);
            FC_UiDrawSpriteSubmit(&left_mark, FC_UiCommonSheetId(FC_UiCommonSheetGet()));
            pos[0] = 917504;
            if (new_val < old_val)
                color = 4;
            else if (new_val > old_val)
                color = 3;
            else
                color = 2;
            FC_UiDrawNumber(font, pos, FC_AS_U16(color), 2, new_val, -1, -1, 8, 0);
            pos[0] = 983040;
            FC_UiDrawZero(&right_mark);
            right_mark.glyph = 2;
            FC_UiCopyPos2(&right_mark.x, pos);
            FC_UiDrawSpriteSubmit(&right_mark, FC_UiCommonSheetId(FC_UiCommonSheetGet()));
        } else {
            pos[0] = 782336;
            FC_UiDrawNumber(font, pos, 2, 2, old_val, -1, -1, 8, 0);
            pos[0] = 946176;
            if (new_val < old_val)
                color = 4;
            else if (new_val > old_val)
                color = 3;
            else
                color = 2;
            FC_UiDrawNumber(font, pos, FC_AS_U16(color), 2, new_val, -1, -1, 8, 0);
        }
    }
}
