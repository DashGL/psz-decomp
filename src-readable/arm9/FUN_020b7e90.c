// FUN_020b7e90 - readable. matched: src/arm9/FUN_020b7e90.c
/* Return 1 if an active actor's gauge percentage is strictly below threshold. */
#include <psz_engine_v4.h>

s32 ActorGauge_IsBelowPercent(ActorGaugeObj *actor, s32 threshold)
{
    if (actor && !ActorGauge_IsDisabled(actor)) {
        s32 *cur_ptr = &actor->cur_val;
        s16 *max_ptr = &actor->max_val;

        if (cur_ptr && max_ptr && *max_ptr > 0) {
            s32 pct = 100 * (*cur_ptr) / (*max_ptr);

            if (pct < threshold)
                return 1;
        }
    }
    return 0;
}
