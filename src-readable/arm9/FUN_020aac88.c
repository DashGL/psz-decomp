// FUN_020aac88 - readable. matched: src/arm9/FUN_020aac88.c
/* Populate a combat attack stat block from the player's equipped weapon elements, ATP/ATA/MST, and buffs. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void PlayerCombat_FillAttackStats(PlayerCombatSource *src, PlayerAttackStatsOut *out_stats, s32 unused_extra)
{
    s32 equip_words[4];
    s32 elem_idx;

    if (src->equip_stats.read_equip_words(equip_words) == 1) {
        for (elem_idx = 0; elem_idx < PLAYER_ATTACK_ELEM_COUNT; elem_idx++)
            out_stats->elem_bonus[elem_idx] = EquipStats_GetElementBonus(&src->equip_stats, equip_words, elem_idx);
    } else {
        for (elem_idx = 0; elem_idx < PLAYER_ATTACK_ELEM_COUNT; elem_idx++)
            out_stats->elem_bonus[elem_idx] = 0;
    }
    out_stats->atp = EquipStats_GetAtp(&src->equip_stats);
    out_stats->ata = EquipStats_GetAta(&src->equip_stats);
    out_stats->mst = EquipStats_GetMst(&src->equip_stats);
    out_stats->weapon_power = src->weapon_power;
    if (src->race_type == 2)
        out_stats->bonus_flags |= 1;
    void *buff_ptr = src->buff_tracker;
    out_stats->buff_a = BuffTracker_GetModifier(buff_ptr);
    out_stats->buff_b = BuffTracker_GetModifier(buff_ptr);
}

#ifdef __cplusplus
}
#endif
