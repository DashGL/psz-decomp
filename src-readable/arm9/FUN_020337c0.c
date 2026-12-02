// FUN_020337c0 - readable. matched: src/arm9/FUN_020337c0.c
/* Copy a pair of signed 16-bit indices. */
#include <psz_stage_v2.h>

void StagePair16_Copy(StagePair16 *out_pair, const StagePair16 *in_pair)
{
    out_pair->first = in_pair->first;
    out_pair->second = in_pair->second;
}
