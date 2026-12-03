// FUN_02070174 - readable. matched: src/arm9/FUN_02070174.c
//
// Dispatches consumable item usage for a living player actor across healing
// mates/fluids/atomizers, traps, material upgrades, and technique disks,
// falling back to the generic item handler for unhandled items.

#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void PlayerItem_UseDispatch(FcItemActor *actor, FcItemKey *item, int mode)
{
    FcItemKey key_cat, key_sub0, key_sub2, key_sub1, key_sub5;

    if (FC_ActorIsDead(actor))
        return;
    key_cat = *item;
    if (FC_ItemCheckCategory(&key_cat, 3)) {
        key_sub0 = *item;
        if (FC_ItemCheckSubtype(&key_sub0, 0)) {
            switch (item->bytes[2]) {
            case 0: FC_ItemUseMonomate(actor, 0, 0, 0); return;
            case 1: FC_ItemUseDimate(actor, 0, 0, 0); return;
            case 2: FC_ItemUseTrimate(actor, 0, 0, 0); return;
            case 3: FC_ItemUseMonofluid(actor, 0, 0, 0); return;
            case 4: FC_ItemUseDifluid(actor, 0, 0, 0); return;
            case 5: FC_ItemUseTrifluid(actor, 0, 0, 0); return;
            case 6: FC_ItemUseSolAtomizer(actor, 0, 0, 0); return;
            case 7: FC_ItemUseMoonAtomizer(actor, 0, 0, 0); return;
            case 8: FC_ItemUseStarAtomizer(actor, 0, 0, 0); return;
            case 9: FC_ItemUseTelepipe(actor, 0, 0, 0); return;
            case 11: FC_ItemUseScapeDoll(actor, 0, 0, 0); return;
            }
        } else {
            key_sub2 = *item;
            if (FC_ItemCheckSubtype(&key_sub2, 2)) {
                switch (item->bytes[2]) {
                case 0: FC_ItemUseHealTrap(actor, 0, 0, 0); return;
                case 1: FC_ItemUseBurnTrap(actor, 0, 0, 0); return;
                case 2: FC_ItemUseFreezeTrap(actor, 0, 0, 0); return;
                case 3: FC_ItemUseLightTrap(actor, 0, 0, 0); return;
                }
            } else {
                key_sub1 = *item;
                if (FC_ItemCheckSubtype(&key_sub1, 1)) {
                    actor->apply_material(item);
                    FC_ActorRefreshEquip(actor);
                    return;
                }
                key_sub5 = *item;
                if (FC_ItemCheckSubtype(&key_sub5, 5)) {
                    actor->learn_tech_disk(item);
                    FC_ActorRefreshEquip(actor);
                    return;
                }
            }
        }
    }
    FC_ItemUseFallback(actor, item, mode);
}

#ifdef __cplusplus
}
#endif
