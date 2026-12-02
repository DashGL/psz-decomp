// FUN_0203c38c - readable. matched: src/arm9/FUN_0203c38c.c
/* Apply a signed PP delta clamped to [0, max_pp] and return the overflow or deficit magnitude. */
#include <psz_stage_v4.h>

s32 PlayerActor_AdjustPp(PlayerActorV4 *actor, s32 delta_pp)
{
    s32 pp_cap = actor->max_pp;
    s32 next_pp = STAGE_V4_ADD_CLAMP_SUM(actor->cur_pp, delta_pp);
    s32 overflow = 0;
    if (next_pp < 0) {
        overflow = crt_abs_v4(next_pp);
        next_pp = 0;
    } else if (next_pp > pp_cap) {
        overflow = next_pp - pp_cap;
        next_pp = pp_cap;
    }
    actor->cur_pp = next_pp;
    return overflow;
}
