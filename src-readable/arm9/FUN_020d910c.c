// FUN_020d910c - readable. matched: src/arm9/FUN_020d910c.c
/* Decrement an interned ServerBrowsing string's reference count and remove it at zero. */
#include "psz_upper_v5.h"

void SbServer_ReleaseKeyString(void *unused_list, const char *str)
{
    SbStringEntry lookup_key;
    lookup_key.text = str;
    SbStringEntry *entry = GsTable_Lookup(SbStringTable_GetOrCreate(unused_list), &lookup_key);
    if (!entry)
        Upper5_AssertFail(g_SbAssertValExpr, g_SbAssertListFile, g_SbAssertReleaseStrFunc, SB_RELEASE_STR_ASSERT_LINE);
    if (entry) {
        s32 remaining = entry->ref_count - 1;
        entry->ref_count = remaining;
        if (!remaining)
            GsTable_Remove(SbStringTable_GetOrCreate(unused_list), &lookup_key);
    }
}
