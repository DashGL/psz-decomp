// FUN_020703e8 - readable. matched: src/arm9/FUN_020703e8.c
//
// Evaluates whether a player actor can currently use a given consumable,
// trap, material, or technique disk based on HP/PP fullness, party status
// ailments or deaths, cast-race restrictions, and stage rules.

#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

int PlayerItem_CanUse(FcItemReceiver *receiver, FcItemKey *item, int threshold)
{
    FcItemKey key_cat, key_sub0, key_sub1, key_sub2, key_sub4, key_sub5;
    int can_use = 0;
    int cat_ok = 0;

    key_cat = *item;
    if (FC_ItemCheckCategory(&key_cat, 3) && !FC_ItemUseBlockedGlobal())
        cat_ok = 1;
    if (cat_ok && FC_ItemCheckRequirement(item, threshold))
        can_use = 1;
    if (can_use) {
        key_sub0 = *item;
        if (FC_ItemCheckSubtype(&key_sub0, 0)) {
            switch (item->bytes[2]) {
            case 0:
            case 1:
            case 2:
                return !FC_ActorHpFull(receiver);
            case 3:
            case 4:
            case 5:
                return !FC_ActorPpFull(receiver);
            case 6:
                if (!FC_ActorActionLocked(receiver)) {
                    for (int slot = 0; slot < 4; slot++) {
                        if (FC_PlayerSlotActive(slot)) {
                            void *ally = FC_PlayerGetBySlot(slot);
                            if (ally && FC_ActorHasAilment(ally))
                                return 1;
                        }
                    }
                }
                break;
            case 7:
                if (!FC_ActorActionLocked(receiver) && receiver->hp_ratio > 60) {
                    for (int slot = 0; slot < 4; slot++) {
                        if (FC_PlayerSlotActive(slot)) {
                            void *ally = FC_PlayerGetBySlot(slot);
                            if (ally && FC_ActorIsDead(ally))
                                return 1;
                        }
                    }
                }
                break;
            case 8:
                for (int slot = 0; slot < 4; slot++) {
                    if (FC_PlayerSlotActive(slot)) {
                        void *ally = FC_PlayerGetBySlot(slot);
                        if (ally && (!FC_ActorHpFull(ally) || FC_ActorHasAilment(ally)))
                            return 1;
                    }
                }
                break;
            case 9:
                if (receiver->race_type != 2 && !FC_ActorActionLocked(receiver) &&
                    !FC_SELECT_BOOL(receiver->status_flags & 0x100000))
                    return 1;
                break;
            case 11:
                if (FC_StageAllowsTelepipe(FC_StageAreaMgr))
                    return 1;
                break;
            case 10:
                return 0;
            }
        } else {
            key_sub1 = *item;
            if (FC_ItemCheckSubtype(&key_sub1, 1)) {
                if (FC_EquipCanApplyMaterial(receiver->equip_ctx, item) == 1)
                    return 1;
            } else {
                key_sub2 = *item;
                if (FC_ItemCheckSubtype(&key_sub2, 2)) {
                    if (receiver->race_type == 2 && !FC_ActorActionLocked(receiver))
                        return 1;
                } else {
                    key_sub4 = *item;
                    if (FC_ItemCheckSubtype(&key_sub4, 4))
                        return 1;
                    key_sub5 = *item;
                    if (FC_ItemCheckSubtype(&key_sub5, 5)) {
                        if (FC_EquipCanLearnTech(receiver->equip_ctx, item) == 1)
                            return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
