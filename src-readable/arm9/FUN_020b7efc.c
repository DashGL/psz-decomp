// FUN_020b7efc - readable. matched: src/arm9/FUN_020b7efc.c
/* Return 1 if a living actor's current HP is at or below the given percentage of max HP. */
#include <psz_engine_v4.h>

s32 ActorHp_IsAtOrBelowPercent(ActorHpObj *actor, s32 percent)
{
    if (actor && !ActorHp_IsDead(actor)) {
        s32 limit = percent * actor->max_hp / 100;

        return actor->cur_hp <= limit;
    }
    return 0;
}
