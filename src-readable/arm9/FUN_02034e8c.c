// FUN_02034e8c - readable. matched: src/arm9/FUN_02034e8c.c
/* Copy a pair of 32-bit values from src_pair into dst_pair. */
#include <psz_stage_col.h>

void StagePair32_Copy(StagePair32 *dst_pair, const StagePair32 *src_pair)
{
    dst_pair->first = src_pair->first;
    dst_pair->second = src_pair->second;
}
