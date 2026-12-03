// FUN_0203a6f8 - readable. matched: src/arm9/FUN_0203a6f8.c
/* Equip a validated weapon item onto a player actor, spawning its primary/offhand models and applying palette state. */
#define G9_USE_ARM_G3D_RES
#define G9_SELF_0203A6F8
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void Player_EquipWeaponModel(G9WeaponEquipActor *actor, G9ItemKey4 *weapon_rec)
{
    G9ItemKey4 key_copy = *weapon_rec;
    s32 rule_desc[5];
    G9WeaponObjPair *weapon_pair;
    G9WeaponModelSlot *mdl_slot;
    if (G9WeaponItem_IsValid(&key_copy, 0)) {
        if (G9Actor_HasWeaponModel(actor->actor_id)) {
            G9WeaponTable_ApplyStats(actor->actor_id, weapon_rec);
            G9GameFlow_CopyRuleDesc(rule_desc, g_G9GameFlowCtx);
            if (!G9PartyRule_CheckMask(rule_desc, 0)) {
                G9WeaponMgr_ReleaseModel(G9DamageNumMgr_GetInstance(), actor->weapon_obj);
                actor->weapon_obj = G9_AS_WEAPON_OBJ_PAIR(
                    G9WeaponMgr_CreateModel(G9DamageNumMgr_GetInstance(), actor->actor_id, weapon_rec));
                G9Actor_SyncEquipData(actor->actor_id, weapon_rec, (actor->equip_bits & G9_WEAPON_SUB_MASK) - 1);
                weapon_pair = actor->weapon_obj;
                if (weapon_pair) {
                    mdl_slot = weapon_pair->primary_mdl;
                    if (mdl_slot && mdl_slot->render_sub)
                        G9_APPLY_WEAPON_PAL(mdl_slot->render_sub, actor->palette_arg);
                    weapon_pair = actor->weapon_obj;
                    mdl_slot = weapon_pair->offhand_mdl;
                    if (mdl_slot && mdl_slot->render_sub)
                        G9_APPLY_WEAPON_PAL(mdl_slot->render_sub, actor->palette_arg);
                    G9WeaponObj_SetVisibility(actor->weapon_obj, 0);
                }
                actor->OnWeaponEquipped();
                actor->action_flags &= ~G9_PLAYER_FLAG_EQUIP_PENDING;
            }
        } else {
            G9WeaponMgr_ReleaseModel(G9DamageNumMgr_GetInstance(), actor->weapon_obj);
            actor->weapon_obj = 0;
            G9WeaponRec_Copy(actor->saved_weapon_rec, weapon_rec);
        }
    }
}

#ifdef __cplusplus
}
#endif
