// FUN_0206da04 - readable. matched: src/arm9/FUN_0206da04.c
/* Draw a pseudo-random integer uniformly in the inclusive [min_val, max_val] span. */
#include <psz_field_ai.h>

u32 EnemySpawn_RandInSpan(void *context, const EnemySpawnSpan *span)
{
    u32 base_val = span->min_val;
    u32 offset_val = FieldRng_NextBounded(FieldRng_GetInstance(), span->max_val - base_val + 1);

    return base_val + offset_val;
}
