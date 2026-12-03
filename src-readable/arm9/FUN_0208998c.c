// FUN_0208998c - readable. matched: src/arm9/FUN_0208998c.c
//
// Draws the weapon element/special level and Photon Art detail page, showing
// element name and level, Photon Art title, PP cost, ATP%, and ATA%.

#include "psz_arm9_final_c.h"

void ItemInspect_DrawWeaponPa(FcItemInspectPanel *panel)
{
    FcUiDrawSprite unused_sprite;
    FcUiInt23 elem_labels;
    u8 pa_text[24];
    FcUiDrawSprite pct_atp, pct_ata;
    int pos[2];
    FcItemKey key;
    int lang_idx, elem_id, pa_id;
    void *font, *msg_mgr;
    u8 *pa_stats;

    FC_UiDrawZero(&unused_sprite);
    lang_idx = FC_HudGetLangTable(FC_HudMgrGetInstance());
    elem_labels = FC_WeaponElemNames;
    msg_mgr = FC_MsgMgrGetInstance();
    if (!msg_mgr)
        return;
    key = panel->item_key;
    if (!FC_WeaponDefFind(&key))
        return;
    pa_stats = FC_PhotonArtStatsFind(panel->item_key.bytes[1], panel->item_word1 & 15);
    if (!panel->text_drawn) {
        FC_UiTextBoxClear(panel->text_box_a, 0);
        FC_UiTextBoxClear(panel->text_box_b, 0);
    }
    font = FC_FontRendererGet();
    if (!font)
        return;
    FC_UiDrawLabelGlyph(58, 720896, 1028096, panel->icon_sheet);
    elem_id = (panel->item_word2 & 253952) >> 13;
    if (elem_id) {
        if (!panel->text_drawn && elem_labels.w[elem_id] != 255 &&
            FC_MsgMgrGetEntry(msg_mgr, lang_idx, 2, elem_labels.w[elem_id]))
            FC_UiDrawLocalizedStr(panel, 2, elem_labels.w[(panel->item_word2 & 253952) >> 13], 0, 12, 0);
        FC_UiDrawLabelGlyph(33, 917504, 1077248, panel->icon_sheet);
        pos[0] = 983040;
        pos[1] = 1077248;
        FC_UiDrawNumber(font, pos, 2, 1, (panel->item_word2 & 3584) >> 9, -1, -1, 8, 0);
    } else
        FC_UiTextBoxDraw(panel->text_box_b, FC_UiDashStr, 72, 12, 2);
    FC_UiDrawLabelGlyph(61, 720896, 1126400, panel->icon_sheet);
    pa_id = panel->item_word1 & 15;
    if (pa_id) {
        if (!panel->text_drawn && FC_PhotonArtGetName(pa_text, panel->item_key.bytes[1], pa_id))
            FC_UiTextBoxDraw(panel->text_box_a, pa_text, 2, 36, 2);
        FC_UiDrawLabelGlyph(71, 720896, 1224704, panel->icon_sheet);
        pos[0] = 917504;
        pos[1] = 1273856;
        FC_UiDrawNumber(font, pos, 2, 3, pa_stats[2], -1, -1, 8, 0);
        FC_UiDrawLabelGlyph(47, 720896, 1323008, panel->icon_sheet);
        pos[0] = 884736;
        pos[1] = 1372160;
        FC_UiDrawNumber(font, pos, 2, 3, pa_stats[0], -1, -1, 8, 0);
        pos[0] = 983040;
        FC_UiDrawZero(&pct_atp);
        pct_atp.glyph = 2;
        FC_UiCopyPos2(&pct_atp.x, pos);
        FC_UiDrawSpriteSubmit(&pct_atp, FC_UiCommonSheetId(FC_UiCommonSheetGet()));
        FC_UiDrawLabelGlyph(50, 720896, 1421312, panel->icon_sheet);
        pos[0] = 884736;
        pos[1] = 1470464;
        FC_UiDrawNumber(font, pos, 2, 3, pa_stats[1], -1, -1, 8, 0);
        pos[0] = 983040;
        FC_UiDrawZero(&pct_ata);
        pct_ata.glyph = 2;
        FC_UiCopyPos2(&pct_ata.x, pos);
        FC_UiDrawSpriteSubmit(&pct_ata, FC_UiCommonSheetId(FC_UiCommonSheetGet()));
    } else if (!panel->text_drawn)
        FC_UiTextBoxDraw(panel->text_box_b, FC_UiDashStr, 72, 36, 2);
    panel->text_drawn = 1;
}
