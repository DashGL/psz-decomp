// FUN_020346f8 - readable. matched: src/arm9/FUN_020346f8.c
/* Forward camera basis application to StageCamera_ApplyBasis. */
#include <psz_stage_col.h>

void StageCamera_ApplyBasisWrapper(void *camera)
{
    StageCamera_ApplyBasis(camera);
}
