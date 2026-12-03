// FUN_020d97c8 - readable. matched: src/arm9/FUN_020d97c8.c
/* Release all interned field key names stored in a ServerBrowsing list and reset count. */
#include "psz_upper_v5.h"

void SbServerList_ReleaseKeyList(SbServerList *list)
{
    s32 key_idx = 0;
    for (; key_idx < list->num_keys; key_idx++)
        SbServer_ReleaseKeyString(list, list->key_list[key_idx]);
    list->num_keys = 0;
}
