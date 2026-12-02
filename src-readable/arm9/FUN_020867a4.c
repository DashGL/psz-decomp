// FUN_020867a4 - readable. matched: src/arm9/FUN_020867a4.c
/* Compute the fixed-point distance between two actors by taking FX_Sqrt of squared distance. */
#include <psz_gameplay_v4.h>

s32 ActorQuery_GetDistanceFx(fx32 *out_dist, u32 actor_a, u32 actor_b)
{
    fx32 dist_sq;

    if (Gp4_ActorCalcDistSq(&dist_sq, actor_a, actor_b)) {
        *out_dist = FX_Sqrt(dist_sq);
        return 1;
    }
    return 0;
}
