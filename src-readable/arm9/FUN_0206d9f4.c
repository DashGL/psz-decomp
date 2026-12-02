// FUN_0206d9f4 - readable. matched: src/arm9/FUN_0206d9f4.c
/* Draw a bounded pseudo-random integer in [0, bound) from the field RNG. */
#include <psz_field_ai.h>

u32 EnemySpawn_RandRange(void *context, u32 bound)
{
    return FieldRng_NextBounded(FieldRng_GetInstance(), bound);
}
