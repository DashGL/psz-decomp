// FUN_0208b99c - readable. matched: src/arm9/FUN_0208b99c.c
/* Check whether the active save character meets level, gender, and class requirements to equip a weapon or armor item. */
#include "psz_game_v9.h"

s32 Item_CanActiveCharEquip(void *unused_ctx, const G9ItemKey4 *item_key)
{
    G9SaveCharProfile *profile;
    G9ItemKey4 key_weap_spec, key_armor, key_weap_sub;
    s32 can_equip = 0;
    if (G9SaveMgr_HasActiveChar(G9SaveMgr_GetInstance()) == 1) {
        profile = G9_AS_SAVE_CHAR_PROFILE(G9SaveMgr_GetActiveSlot(G9SaveMgr_GetInstance()));
        G9Char_ResolveClassIndex(profile->race, profile->job_class);
        switch (item_key->bytes[0]) {
        case G9_ITEM_CAT_WEAPON: {
            G9EquipSpecRec *spec;
            key_weap_sub = *item_key;
            if (G9ItemKey_HasSubKind(&key_weap_sub, G9_WEAPON_SUB_ALL_EQUIP)) {
                can_equip = 1;
                break;
            }
            key_weap_spec = *item_key;
            spec = G9_AS_EQUIP_SPEC_REC(G9ItemDB_GetWeaponSpec(&key_weap_spec));
            if (spec) {
                s32 job_cls, gender, race, level;
                job_cls = profile->job_class;
                race = profile->race;
                gender = profile->gender;
                level = profile->level;
                can_equip = 0;
                if (G9_ENUM_BOOL(G9_AS_S32(spec->weapon_req_lv) <= level)) {
                    if (G9_ENUM_BOOL_NZ((G9_VOL_LOAD_U32(spec->weapon_flags) >> 18) & (1 << gender))) {
                        u32 mask = spec->weapon_flags;
                        s32 cls_idx = G9Char_ResolveClassIndex(race, job_cls);
                        if (G9_ENUM_BOOL_NZ((mask >> 20) & (1 << cls_idx)))
                            can_equip = 1;
                    }
                }
            }
            break;
        }
        case G9_ITEM_CAT_ARMOR: {
            G9EquipSpecRec *spec;
            key_armor = *item_key;
            spec = G9_AS_EQUIP_SPEC_REC(G9ItemDB_GetArmorSpec(&key_armor));
            if (spec) {
                s32 job_cls, gender, race, level;
                job_cls = profile->job_class;
                race = profile->race;
                gender = profile->gender;
                level = profile->level;
                can_equip = 0;
                if (G9_ENUM_BOOL(G9_AS_S32(spec->armor_req_lv) <= level)) {
                    if (G9_ENUM_BOOL_NZ(G9_VOL_LOAD_U16(spec->armor_equip_mask) & (1 << gender))) {
                        u32 mask = spec->armor_equip_mask;
                        s32 cls_idx = G9Char_ResolveClassIndex(race, job_cls);
                        if (G9_ENUM_BOOL_NZ((mask >> 2) & (1 << cls_idx)))
                            can_equip = 1;
                    }
                }
            }
            break;
        }
        default:
            can_equip = 1;
            break;
        }
    }
    return can_equip;
}
