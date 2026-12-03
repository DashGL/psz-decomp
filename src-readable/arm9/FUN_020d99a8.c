// FUN_020d99a8 - readable. matched: src/arm9/FUN_020d99a8.c
/* Verify that a complete set of expected server key fields is present within the remaining input buffer. */
#include "psz_upper_v9.h"

s32 Sb_AllKeysPresent(SbServerList *slist, const u8 *buf, s32 remaining)
{
    s32 key_count = Gs_ArrayLength(slist->key_list);
    s32 idx = 0;
    for (; idx < key_count; idx++) {
        SbKeyField *field = Gs_ArrayNth(slist->key_list, idx);
        switch (field->key_type) {
        case SB_KEY_TYPE_BYTE:
            buf += 1;
            remaining -= 1;
            break;
        case SB_KEY_TYPE_SHORT:
            buf += 2;
            remaining -= 2;
            break;
        case SB_KEY_TYPE_STRING:
            if (remaining < 1)
                return 0;
            {
                u8 token = *buf;
                buf++;
                remaining--;
                if (token == SB_KEY_STRING_LITERAL_MARK) {
                    s32 str_len = Sb_NullTermStrLen(buf, remaining);
                    if (str_len == -1)
                        return 0;
                    buf += str_len;
                    remaining -= str_len;
                }
            }
            break;
        default:
            Upper9_AssertFail(g_SbAssertZeroExpr, g_SbServerListFileStr, g_SbAllKeysFuncStr, SB_ASSERT_ALLKEYS_LINE);
            return 0;
        }
        if (remaining < 0)
            return 0;
    }
    return 1;
}
