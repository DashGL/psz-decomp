// FUN_02083da8 - readable. matched: src/arm9/FUN_02083da8.c
/* Initialize an AreaTransformBlock with the shared default scalar and four vectors. */
#include <psz_save.h>

extern VecFx32 g_AreaDefaultVec;
extern fx32 g_AreaDefaultScalar;

AreaTransformBlock *AreaTransform_Init(AreaTransformBlock *block)
{
    block->scalar = g_AreaDefaultScalar;
    block->vec_a = g_AreaDefaultVec;
    block->vec_b = g_AreaDefaultVec;
    block->vec_c = g_AreaDefaultVec;
    block->vec_d = g_AreaDefaultVec;
    return block;
}
