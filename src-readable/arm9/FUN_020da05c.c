// FUN_020da05c - readable. matched: src/arm9/FUN_020da05c.c
/* Parse a master-server key-list message and populate slist->key_list with interned field descriptors. */
#include "psz_upper_v9.h"

s32 Sb_ProcessKeyList(SbServerList *slist, const u8 *buf, s32 remaining)
{
    SbKeyField field;
    s32 name_len;
    s32 key_count = *buf;
    s32 idx;
    buf++;
    remaining--;
    if (slist->key_list)
        Sb_ServerListClearKeys(slist);
    slist->key_list = Gs_ArrayNew(SB_KEY_FIELD_ELEM_SIZE, key_count, 0);
    if (!slist->key_list)
        return SB_ERR_ALLOC;
    for (idx = 0; idx < key_count; idx++) {
        if (remaining < 2)
            return SB_ERR_PARSE;
        name_len = Sb_NullTermStrLen(buf + 1, remaining - 1);
        if (name_len == -1)
            return SB_ERR_PARSE;
        field.key_type = *buf;
        field.key_id = Sb_ServerListInternKey(slist, buf + 1);
        Gs_ArrayAppend(slist->key_list, &field);
        buf += name_len + 1;
        remaining -= name_len + 1;
    }
    return 0;
}
