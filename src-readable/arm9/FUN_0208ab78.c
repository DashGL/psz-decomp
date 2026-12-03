// FUN_0208ab78 - readable. matched: src/arm9/FUN_0208ab78.c
/* Draw equipped-vs-selected item stat comparisons, category icon, label icon, and numeric stat summary in the item UI. */
#include "psz_game_v9.h"

void ItemUi_DrawStatComparison(G9ItemCompareUi *ui, u8 *item_buf)
{
    G9ItemStatRecord eq_weapon, eq_armor, selected;
    G9ScreenPair2D num_pos;
    void *font_mgr;
    if (!ui->stat_panel)
        return;
    if (!G9SaveMgr_HasActiveChar(G9SaveMgr_GetInstance()))
        return;
    eq_weapon = *G9_AS_ITEM_STAT_REC(G9SaveMgr_GetEquippedWeapon(G9SaveMgr_GetInstance()));
    eq_armor = *G9_AS_ITEM_STAT_REC(G9SaveMgr_GetEquippedArmor(G9SaveMgr_GetInstance()));
    font_mgr = G9FontMgr_GetInstance();
    if (!font_mgr)
        return;
    {
        s32 sub_off = G9ItemUi_ResolveSubOffset(ui, item_buf);
        s32 icon_id, stat_val;
        selected = ui->selected_rec;
        if (ui->normalize_flag)
            G9ItemRec_Normalize(&selected);
        switch ((sub_off + item_buf)[2]) {
        case 1:
            icon_id = 47;
            G9StatUi_DrawWeaponCmpA(ui->stat_panel, &eq_weapon, -1);
            G9StatUi_DrawWeaponCmpA(ui->stat_panel, &selected, ui->compare_col);
            break;
        case 2:
            icon_id = 48;
            G9StatUi_DrawArmorCmpA(ui->stat_panel, &eq_armor, -1);
            G9StatUi_DrawArmorCmpA(ui->stat_panel, &selected, ui->compare_col);
            break;
        case 3:
            icon_id = 49;
            G9StatUi_DrawArmorCmpB(ui->stat_panel, &eq_armor, -1);
            G9StatUi_DrawArmorCmpB(ui->stat_panel, &selected, ui->compare_col);
            break;
        case 4:
            icon_id = 50;
            G9StatUi_DrawWeaponCmpB(ui->stat_panel, &eq_weapon, -1);
            G9StatUi_DrawWeaponCmpB(ui->stat_panel, &selected, ui->compare_col);
            break;
        case 5:
            icon_id = 51;
            G9StatUi_DrawWeaponCmpC(ui->stat_panel, &eq_weapon, -1);
            G9StatUi_DrawWeaponCmpC(ui->stat_panel, &selected, ui->compare_col);
            break;
        default:
            return;
        }
        G9UiIcon_DrawAt(icon_id, G9_STAT_ICON_X, G9_STAT_ICON_Y, ui->icon_tex_ctx);
        G9UiIcon_DrawAt(G9_STAT_LABEL_ICON, G9_STAT_LABEL_X, G9_STAT_LABEL_Y,
                        G9UiTexMgr_GetIconCtx(G9UiTexMgr_GetInstance()));
        stat_val = G9Item_ResolveStatLabelVal((sub_off + item_buf)[2], G9_AS_S8_PTR(sub_off + item_buf)[5]);
        num_pos = G9_STAT_UI_POS_REF;
        G9FontMgr_DrawNumber(font_mgr, &num_pos, 2, 3, stat_val, -1, -1, 8, 0);
    }
}
