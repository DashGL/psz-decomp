// FUN_020b72f8 - readable. matched: src/arm9/FUN_020b72f8.c
/* Reload base character stats and apply HP/PP material bonuses plus unit-slot modifiers. */
#include <psz_engine_v5.h>

void CharStats_RefreshFromBase(CharEquipCtx *ctx)
{
    EquipItemRecord hp_units[EQUIP_UNIT_SLOT_COUNT];
    EquipItemRecord pp_units[EQUIP_UNIT_SLOT_COUNT];
    s32 mat_hp, mat_pp;
    CharStatBlock *stats = &ctx->stats;

    CharStats_LoadBase(ctx->profile_key, stats->char_level, stats);
    mat_hp = stats->mat_hp_count;
    mat_pp = stats->mat_pp_count;
    EquipUnit_CollectAllSlots(ctx, hp_units);
    stats->max_hp += 2 * mat_hp + EquipUnit_AggregateEffect(ctx, hp_units, EQUIP_EFF_HP_MOD);
    EquipUnit_CollectAllSlots(ctx, pp_units);
    stats->max_pp += 2 * mat_pp + EquipUnit_AggregateEffect(ctx, pp_units, EQUIP_EFF_PP_MOD);
}
