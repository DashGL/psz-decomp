// FUN_020c2974 - readable. matched: src/arm9/FUN_020c2974.c
/* Free and clear all three array-allocated buffers in a tri-buffer entry. */
#include "psz_upper_v2.h"

void UpperRes_ReleaseTriBuffers(s32 mgr_unused, UpperTriBufferEntry *entry)
{
    if (entry->buf_a) {
        psz_delete_array(entry->buf_a);
        entry->buf_a = 0;
    }
    if (entry->buf_b) {
        psz_delete_array(entry->buf_b);
        entry->buf_b = 0;
    }
    if (entry->buf_c) {
        psz_delete_array(entry->buf_c);
        entry->buf_c = 0;
    }
}
