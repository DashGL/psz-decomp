// FUN_02036368 - readable. matched: src/arm9/FUN_02036368.c
/* Normalize a 3D fixed-point direction vector in place when any component is nonzero. */
#include <psz_stage_col.h>

void StageVec3_NormalizeIfNonZero(VecFx32 *dir_vec)
{
    if (dir_vec->x || dir_vec->y || dir_vec->z)
        StageVec3_NormalizeHw(dir_vec, dir_vec);
}
