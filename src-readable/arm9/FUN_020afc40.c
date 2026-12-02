// FUN_020afc40 - readable. matched: src/arm9/FUN_020afc40.c
/* Copy the nearest neighbor's velocity vector, normalize it, and scale it to the boid steering step. */
#include <psz_ui_v3.h>

void BoidActor_CalcNearestDir(VecFx32 *out_dir, BoidActor *boid)
{
    *out_dir = boid->nearest_neighbor->velocity;
    VecFx32_Normalize(out_dir);
    VecFx32_Scale(out_dir, BOID_DIR_SCALE);
}
