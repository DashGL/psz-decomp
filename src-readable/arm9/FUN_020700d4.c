// FUN_020700d4 - readable. matched: src/arm9/FUN_020700d4.c
/* Add a signed PP delta clamped to [0, max_pp], returning any overflow or underflow amount. */
#include <psz_gameplay_v4.h>

s32 FieldActorStats_AddPpClamped(FieldActorStats *stats, s32 delta)
{
    s32 next_pp = stats->cur_pp + delta;

    if (delta > 0) {
        s32 limit = stats->max_pp;
        if (limit >= next_pp) {
            stats->cur_pp = next_pp;
            return 0;
        }
        stats->cur_pp = limit;
        return next_pp - stats->max_pp;
    }
    if (delta < 0) {
        if (next_pp < 0)
            return -next_pp;
        stats->cur_pp = next_pp;
        return 0;
    }
    return 0;
}
