// FUN_02037208 - readable. matched: src/arm9/FUN_02037208.c
/* Forward a stage actor's PRNG range request to StageRng_RandRange. */
#include <psz_stage_col.h>

u32 StageActor_RandRange(void *actor_ctx, u32 upper_bound)
{
    return StageRng_RandRange(upper_bound);
}
