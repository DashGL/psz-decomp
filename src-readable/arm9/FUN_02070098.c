// FUN_02070098 - readable. matched: src/arm9/FUN_02070098.c
/* Add a signed HP delta clamped to [0, max_hp], returning any overflow or underflow amount. */
#include <psz_gameplay_v4.h>

s32 FieldActorStats_AddHpClamped(FieldActorStats *stats, s32 delta)
{
    s32 next_hp = stats->cur_hp + delta;

    if (delta > 0) {
        s32 limit = stats->max_hp;
        if (limit >= next_hp) {
            stats->cur_hp = next_hp;
            return 0;
        }
        stats->cur_hp = limit;
        return next_hp - stats->max_hp;
    }
    if (delta < 0) {
        if (next_hp < 0)
            return -next_hp;
        stats->cur_hp = next_hp;
        return 0;
    }
    return 0;
}
