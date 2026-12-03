// FUN_020df4b0 - readable. matched: src/arm9/FUN_020df4b0.c
/* Free all allocated label and value strings in a DWC HTTP header pair array. */
#include "psz_upper_v5.h"

void DwcHttp_FreeHeaderPairs(DwcHttpWork *http, DwcHttpHeaderPair *pairs, s32 pair_count)
{
    s32 pair_idx;
    void (*free_cb)(const char *, void *, u32) = http->free_fn;
    for (pair_idx = 0; pair_idx < pair_count; pair_idx++, pairs++) {
        if (pairs->label) {
            free_cb(g_DwcHttpFreeLabelTag, pairs->label, 0);
            pairs->label = 0;
        }
        if (pairs->value) {
            free_cb(g_DwcHttpFreeValueTag, pairs->value, 0);
            pairs->value = 0;
        }
    }
}
