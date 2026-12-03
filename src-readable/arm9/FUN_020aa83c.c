// FUN_020aa83c - readable. matched: src/arm9/FUN_020aa83c.c
// Builds a Photon Blast attack stat block from equipped mag stats, synchro rate,
// and active chain count for damage (35), party buff (36), or debuff (37) modes.
#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void FUN_020aa83c(FcPbActor *actor, FcPbStatBlock *stats, int pb_mode) {
    FcPbItemRecord weapon, mag, armor;
    int synchro_rate = 0;
    int chain_count = FC_PbChainCountGet(actor);

    if (!actor->equip.get_weapon(&weapon))
        FC_ItemClearEmpty(&weapon);
    if (!actor->equip.get_mag(&mag))
        FC_ItemClearEmpty(&mag);
    if (!actor->equip.get_armor(&armor))
        FC_ItemClearEmpty(&armor);

    stats->type_kind = 0;
    stats->attack_class = 3;
    stats->mag_power_sum = actor->base_pb_power +
                           (((mag.words[1] & 0x7f000000) >> 24) +
                            (((mag.words[0] & 0x000007f0) >> 4) +
                             (((mag.words[0] & 0x01fc0000) >> 18) +
                              ((mag.words[0] & 0x0003f800) >> 11))));
    stats->owner_id = FC_ActorGetOwnerId(actor);
    stats->chain_count = chain_count;
    if (!FC_ItemIsEmpty(&mag))
        synchro_rate = FC_EXTRACT_SYNCHRO(mag.words[0]);

    switch (pb_mode) {
    case 35:
        stats->damage_flat = 0;
        if (chain_count > 0 && chain_count <= 4) {
            stats->damage_scale = actor->chain_power[chain_count - 1];
            stats->damage_scale = stats->damage_scale * synchro_rate / 100;
        } else
            stats->damage_scale = 0;
        stats->damage_extra = 0;
        stats->hit_mode = 3;
        stats->pb_variant = 1;
        break;
    case 36:
        stats->buff_kind = 2;
        stats->buff_tier = 5;
        stats->buff_duration = (actor->buff_base + actor->buff_scale * synchro_rate / 100) * 30;
        stats->buff_chance = 100;
        stats->buff_apply = 1;
        stats->hit_mode = 2;
        stats->pb_variant = 2;
        break;
    case 37:
        stats->debuff_level = -chain_count;
        stats->debuff_chance = 100;
        stats->debuff_apply = 1;
        stats->debuff_duration = (actor->debuff_base + actor->debuff_scale * synchro_rate / 100) * 30;
        stats->pb_variant = 3;
        break;
    }
}

#ifdef __cplusplus
}
#endif
