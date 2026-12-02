// FUN_02081e34 - readable. matched: src/arm9/FUN_02081e34.c
/* Zero all three components of a stage trigger VecFx32. */
#include <psz_gameplay_v2.h>

void StageTriggerVec_Zero(VecFx32 *vec)
{
    vec->x = 0;
    vec->y = 0;
    vec->z = 0;
}
