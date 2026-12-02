// FUN_020b551c - readable. matched: src/arm9/FUN_020b551c.c
/* Schedule three staggered triple-hit event callbacks scaled by rate. */
#include <psz_engine_v2.h>

void EventSeq_ScheduleTripleHit(s32 ctx, s32 owner_id, s32 rate)
{
    EventTimer_Schedule(FixedMath_Div(EVENT_HIT_DELAY_1, rate), EventSeq_TripleHitCb, owner_id, EVENT_HIT_PARAM_KIND);
    EventTimer_Schedule(FixedMath_Div(EVENT_HIT_DELAY_2, rate), EventSeq_TripleHitCb, owner_id, EVENT_HIT_PARAM_KIND);
    EventTimer_Schedule(FixedMath_Div(EVENT_HIT_DELAY_3, rate), EventSeq_TripleHitCb, owner_id, EVENT_HIT_PARAM_KIND);
}
