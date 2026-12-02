// FUN_02011c70 - readable. matched: src/arm9/FUN_02011c70.c
/* Compute the full start and end memory bounds of an expanded-heap block including alignment padding. */
#include <psz_sdk_arm.h>

void NNSi_FndExpHeapGetRegionOfMBlock(NnsFndMemRegion *out_region, NnsFndExpMBlock *mblock)
{
    out_region->start = SDK_ARM_MBLOCK_REGION_START(mblock);
    out_region->end = SDK_ARM_MBLOCK_REGION_END(mblock);
}
