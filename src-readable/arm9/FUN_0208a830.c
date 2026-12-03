// FUN_0208a830 - readable. matched: src/arm9/FUN_0208a830.c
//
// Draws the miscellaneous item inspection card (consumables, technique disks,
// materials, traps, and unit items): description text, tech disk required
// level and equip icons, stack limit, and rarity stars.

#include "psz_arm9_final_c.h"

void ItemInspect_DrawMiscItem(FcItemInspectPanel *panel)
{
    FcTechDiskReq req_info;
    int pos[2], price_pos[2];
    FcItemKey key, key0, key2, key1, key5, key34, price_key;
    FcItemDefHdr *item_def;
    FcPlayerSaveView *player;
    void *text, *font;
    int color;

    key = panel->item_key;
    item_def = FC_ItemDefFind(&key);
    if (!item_def)
        return;

    switch (panel->item_key.bytes[1]) {
    case 0:
        if (!panel->text_drawn) {
            key0 = panel->item_key;
            text = FC_ItemGetDescText(&key0, 0);
            if (text) {
                FC_UiTextBoxDraw(panel->text_box_a, text, 0, 0, 2);
                panel->text_drawn = 1;
            }
        }
        break;
    case 2:
        FC_UiDrawLabelGlyph(52, 720896, 1028096, panel->icon_sheet);
        if (!panel->text_drawn) {
            key2 = panel->item_key;
            text = FC_ItemGetDescText(&key2, 0);
            if (text) {
                FC_UiTextBoxDraw(panel->text_box_b, text, 72, 12, 2);
                panel->text_drawn = 1;
            }
        }
        break;
    case 1:
        FC_UiDrawLabelGlyph(59, 720896, 1028096, panel->icon_sheet);
        if (!panel->text_drawn) {
            key1 = panel->item_key;
            text = FC_ItemGetDescText(&key1, 0);
            if (text) {
                FC_UiTextBoxDraw(panel->text_box_b, text, 72, 12, 2);
                panel->text_drawn = 1;
            }
        }
        FC_UiDrawLabelGlyph(69, 720896, 1368064, panel->icon_sheet);
        FC_UiDrawLabelGlyph(33, 720896, 1368064, panel->icon_sheet);
        if (FC_SaveIsReady(FC_SaveGetInstance())) {
            player = FC_SaveGetPlayer(FC_SaveGetInstance());
            font = FC_FontRendererGet();
            if (font && panel->equip_ctx) {
                req_info = *FC_TechDiskReqFind(panel->item_key.bytes[2], (panel->item_word1 & 0x3fc000) >> 14);
                if (FC_AS_INT(player->level) >= FC_AS_INT(req_info.bytes[12]))
                    color = 2;
                else
                    color = 4;
                pos[0] = 917504;
                pos[1] = 1368064;
                FC_UiDrawNumber(font, pos, FC_AS_U16(color), 3, req_info.bytes[12], -1, -1, 8, 0);
            }
        }
        FC_UiDrawClassIcons(panel);
        break;
    case 5:
        FC_UiDrawLabelGlyph(60, 720896, 1028096, panel->icon_sheet);
        if (!panel->text_drawn) {
            key5 = panel->item_key;
            text = FC_ItemGetDescText(&key5, 0);
            if (text) {
                FC_UiTextBoxDraw(panel->text_box_b, text, 72, 12, 2);
                panel->text_drawn = 1;
            }
        }
        break;
    case 3:
    case 4:
        if (!panel->text_drawn) {
            key34 = panel->item_key;
            text = FC_ItemGetDescText(&key34, 0);
            if (text) {
                FC_UiTextBoxDraw(panel->text_box_a, text, 72, 0, 2);
                panel->text_drawn = 1;
            }
        }
        break;
    case 6:
        break;
    }

    if (panel->item_key.bytes[1] != 1) {
        FC_UiDrawLabelGlyph(95, 720896, 1421312, panel->icon_sheet);
        font = FC_FontRendererGet();
        price_pos[0] = FC_UiCoordTable[19];
        price_pos[1] = FC_UiCoordTable[20];
        if (font) {
            price_key = panel->item_key;
            FC_UiDrawNumber(font, price_pos, 2, 2, FC_ItemGetPrice(&price_key), -1, -1, 8, 0);
        }
    }

    FC_UiDrawRarityStars(panel, item_def->rank + 1);
}
