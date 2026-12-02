// FUN_020bcda0 - readable. matched: src/arm9/FUN_020bcda0.c
/* Copy a 16-bit index pair from src to dst. */
#include <psz_engine_ext.h>

void IndexPair_Copy(IndexPair16 *dst, const IndexPair16 *src)
{
    dst->first = src->first;
    dst->second = src->second;
}
