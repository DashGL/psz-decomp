// FUN_0203b638 - readable. matched: src/arm9/FUN_0203b638.c
/* Deduct a percentage-discounted PP cost from a player actor if it uses PP and has enough remaining. */
#include <psz_stage_v5.h>

s32 PlayerActor_ConsumePPDiscountedV5(PlayerActorV5 *actor, u32 base_cost, u32 discount_pct)
{
    s32 consumed = 0;
    PlayerVitalBlockV5 *vitals = &actor->vitals;
    s32 final_cost = PLAYER_V5_PP_COST(base_cost, discount_pct);

    if (final_cost >= 0) {
        if (PlayerActor_UsesPPResourceV5(actor) == 1) {
            if (final_cost <= vitals->pp) {
                vitals->pp -= final_cost;
                consumed = 1;
            }
        } else
            consumed = 1;
    }
    return consumed;
}
