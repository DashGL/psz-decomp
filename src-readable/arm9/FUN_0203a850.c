// FUN_0203a850 - readable. matched: src/arm9/FUN_0203a850.c
/* Equip a validated armor/shield model onto a player actor, apply palette state, and optionally reset photon gauge. */
#define G9_USE_ARM_G3D_RES
#define G9_SELF_0203A850
#include "psz_game_v9.h"

void Player_EquipArmorModel(G9ArmorEquipActor *actor, G9ItemKey4 *armor_rec, s32 reset_gauge)
{
    G9ItemKey4 first_copy, second_copy;
    first_copy = *armor_rec;
    if (G9WeaponItem_IsValid(&first_copy, 0)
        && ((second_copy = *armor_rec), G9ItemKey_HasSubKind(&second_copy, G9_WEAPON_SUB_ALL_EQUIP))
        && G9_AS_S32(armor_rec->bytes[3]) < G9_ARMOR_MAX_VARIANT) {
        if (G9Actor_HasArmorModel(actor->actor_id)) {
            G9WeaponObjPair *armor_pair;
            G9WeaponMgr_ReleaseModel(G9DamageNumMgr_GetInstance(), actor->armor_obj);
            actor->armor_obj = G9_AS_WEAPON_OBJ_PAIR(
                G9WeaponMgr_CreateModel(G9DamageNumMgr_GetInstance(), actor->actor_id, armor_rec));
            G9WeaponRec_Copy(actor->saved_armor_rec, armor_rec);
            armor_pair = actor->armor_obj;
            if (armor_pair)
                G9WeaponObj_SetVisibility(armor_pair, 0);
            armor_pair = actor->armor_obj;
            if (armor_pair) {
                G9WeaponModelSlot *mdl_slot = armor_pair->primary_mdl;
                if (mdl_slot && mdl_slot->render_sub)
                    G9_APPLY_WEAPON_PAL(mdl_slot->render_sub, actor->palette_arg);
                armor_pair = actor->armor_obj;
                mdl_slot = armor_pair->offhand_mdl;
                if (mdl_slot && mdl_slot->render_sub)
                    G9_APPLY_WEAPON_PAL(mdl_slot->render_sub, actor->palette_arg);
            }
            actor->action_flags &= ~G9_PLAYER_FLAG_ARMOR_PEND;
        } else {
            G9WeaponMgr_ReleaseModel(G9DamageNumMgr_GetInstance(), actor->armor_obj);
            actor->armor_obj = 0;
            G9WeaponRec_Copy(actor->saved_armor_rec, armor_rec);
        }
    } else {
        G9WeaponMgr_ReleaseModel(G9DamageNumMgr_GetInstance(), actor->armor_obj);
        actor->armor_obj = 0;
        G9WeaponRec_Copy(actor->saved_armor_rec, armor_rec);
    }
    if (reset_gauge)
        actor->photon_gauge = 0;
    actor->armor_model_kind = G9_AS_S8(G9ArmorRec_GetModelKind(armor_rec));
}
