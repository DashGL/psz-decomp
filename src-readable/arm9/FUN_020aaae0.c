// FUN_020aaae0 - readable. matched: src/arm9/FUN_020aaae0.c
// Populates a player defense stat block (DFP, EVP, elemental/status resistances,
// max HP/PP, and active status flags) from base stats, equipment, and buffs.
#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void FUN_020aaae0(FcDefenseSourceActor *actor, FcDefenseStatBlock *stats) {
    int weapon[4], armor[4], mag[4];
    int special, factor, value, idx;

    actor->equip.get_weapon(weapon);
    actor->equip.get_armor(armor);
    actor->equip.get_mag(mag);

    special = FC_ActorGetSpecialBase(actor);
    if (special)
        value = FC_StatsGetBaseDfp(&actor->equip, special);
    else {
        factor = FC_StatusGetBuffFactor(&actor->status_ctx, 1);
        value = (FC_StatsGetBaseDfp(&actor->equip, 0) * factor) >> 12;
    }
    stats->base_dfp = value;
    stats->bonus_dfp = 0;
    stats->bonus_dfp += FC_StatsGetArmorDfp(&actor->equip, armor);
    stats->bonus_dfp += FC_StatsGetWeaponDfp(&actor->equip, weapon);
    stats->bonus_dfp += FC_StatsGetUnitDfp(&actor->equip);
    stats->bonus_dfp += FC_StatsGetSetDfp(&actor->equip, weapon, mag);
    if (!FC_ItemIsEmpty(mag)) {
        stats->armor_dfp = FC_StatsGetMagDfp(&actor->equip, mag);
        for (idx = 0; idx < 5; ++idx)
            stats->elem_resist[idx] = FC_StatsGetElemResist(&actor->equip, mag, idx);
    } else {
        stats->armor_dfp = 0;
        for (idx = 0; idx < 5; ++idx)
            stats->elem_resist[idx] = 0;
    }

    value = FC_StatsGetBaseEvp(&actor->equip);
    stats->base_evp = (value * FC_StatusGetBuffFactor(&actor->status_ctx, 1)) >> 12;
    stats->bonus_evp = 0;
    stats->bonus_evp += FC_StatsGetArmorEvp(&actor->equip, armor);
    stats->bonus_evp += FC_StatsGetWeaponEvp(&actor->equip, weapon);
    stats->bonus_evp += FC_StatsGetUnitEvp(&actor->equip);
    stats->bonus_evp += FC_StatsGetSetEvp(&actor->equip, weapon, mag);
    if (!FC_ItemIsEmpty(mag))
        stats->armor_evp = FC_StatsGetMagEvp(&actor->equip, mag);
    else
        stats->armor_evp = 0;

    stats->trap_resist = FC_StatsGetTrapResist(&actor->equip);
    stats->status_resist = FC_StatsGetStatusResist(&actor->equip);
    stats->freeze_resist = FC_StatsGetFreezeResist(&actor->equip);
    stats->max_hp = actor->max_hp;
    stats->max_pp = actor->max_pp;
    {
        int *status_ptr = &actor->status_ctx;
        stats->status_busy_a = FC_HitboxOwnerBusy(status_ptr);
        stats->status_busy_b = FC_HitboxOwnerBusy(status_ptr);
    }
}

#ifdef __cplusplus
}
#endif
