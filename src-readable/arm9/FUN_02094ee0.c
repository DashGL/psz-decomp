// FUN_02094ee0 - readable. matched: src/arm9/FUN_02094ee0.c
/* Query the field player's current attack parameters and configure the active hitbox arc volume. */
#include <psz_ui_v6.h>

void FieldPlayer_UpdateAttackHitbox(FieldPlayerActor *player)
{
    AttackWeaponInfo atk_info;

    if (player->hitbox_ctrl) {
        switch (player->attack_cat) {
        case FIELD_PLAYER_ATK_CAT_MELEE:
        case FIELD_PLAYER_ATK_CAT_TECH:
            break;
        default:
            return;
        }
        if (UiV6_WeaponQueryAtkInfo(player->actor_id, player->equip_key, &atk_info)) {
            if (player->attack_cat != FIELD_PLAYER_ATK_CAT_MELEE ||
                player->attack_sub != FIELD_PLAYER_ATK_SUB_SPECIAL) {
                UiV6_HitboxSetArcVolume(player->hitbox_ctrl, UIV6_TO_S32(atk_info.range_code) << 9,
                    atk_info.arc_angle, atk_info.hit_limit);
            } else {
                u8 sub_id = player->equip_key[1];
                s32 special_idx = UiV6_PlayerGetSpecialIndex(player);
                AttackSpecialParam *sp_param = UiV6_WeaponQuerySpecialParam(sub_id, special_idx);
                u16 arc_angle = UIV6_DEG_TO_FX_ANGLE(sp_param->arc_deg);

                UiV6_HitboxSetArcVolume(player->hitbox_ctrl, UIV6_TO_S32(sp_param->range_code) << 9,
                    arc_angle, UIV6_TO_S32(atk_info.hit_limit) + sp_param->extra_hits);
            }
        }
    }
}
