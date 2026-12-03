// FUN_0208b2a4 - readable. matched: src/arm9/FUN_0208b2a4.c
/* Render the 7 class-equip-eligibility icons for an item preview, highlighting the active character's own class. */
#include "psz_game_v9.h"

void ItemUi_DrawClassIcons(G9ItemPreviewUi *ui)
{
    G9ClassIconTable icon_ids;
    G9IconDrawCmd draw_cmd;
    G9ItemKey4 key_weapon, key_armor, key_cons;
    if (!G9ItemIcon_CanRender(ui, ui))
        return;
    if (G9SaveMgr_HasActiveChar(G9SaveMgr_GetInstance())) {
        G9SaveCharProfile *profile = G9_AS_SAVE_CHAR_PROFILE(G9SaveMgr_GetActiveSlot(G9SaveMgr_GetInstance()));
        s32 player_cls, cls_idx, usable;
        u16 fallback_id;
        icon_ids = g_G9ClassIconTable;
        player_cls = G9Char_ResolveClassIndex(profile->race, profile->job_class);
        vec16_zero(G9_AS_VECFX16_PTR(&draw_cmd));
        draw_cmd.pos_x = G9_CLASS_ICON_START_X;
        draw_cmd.pos_y = draw_cmd.pos_x * 2;
        fallback_id = icon_ids.sprite_ids[7];
        for (cls_idx = 0; cls_idx < G9_CLASS_ICON_COUNT; ++cls_idx) {
            if (cls_idx == player_cls) {
                draw_cmd.sprite_id = G9_CLASS_HIGHLIGHT_ICON;
                G9UiSprite_Draw(&draw_cmd, ui->tex_ctx);
            }
            usable = 0;
            switch (ui->item_key.bytes[0]) {
            case G9_ITEM_CAT_WEAPON: {
                G9EquipSpecRec *spec;
                key_weapon = ui->item_key;
                spec = G9_AS_EQUIP_SPEC_REC(G9ItemDB_GetWeaponSpec(&key_weapon));
                if (spec)
                    usable = ((spec->weapon_flags >> 20) & (1 << cls_idx)) != 0;
                break;
            }
            case G9_ITEM_CAT_ARMOR: {
                G9EquipSpecRec *spec;
                key_armor = ui->item_key;
                spec = G9_AS_EQUIP_SPEC_REC(G9ItemDB_GetArmorSpec(&key_armor));
                if (spec)
                    usable = ((G9_AS_U32(spec->armor_equip_mask) >> 2) & (1 << cls_idx)) != 0;
                break;
            }
            case G9_ITEM_CAT_CONSUMABLE:
                key_cons = ui->item_key;
                if (G9ItemKey_HasSubKind(&key_cons, 1))
                    usable = G9Item_IsUsableByClass(ui, ui->item_key.bytes[2], cls_idx);
                break;
            }
            if (usable == 1)
                draw_cmd.sprite_id = icon_ids.sprite_ids[cls_idx];
            else
                draw_cmd.sprite_id = fallback_id;
            G9UiSprite_Draw(&draw_cmd, ui->tex_ctx);
            draw_cmd.pos_x += G9_CLASS_ICON_STEP_X;
        }
    }
}
