// FUN_02088d74 - readable. matched: src/arm9/FUN_02088d74.c
/* Compare a 4-byte item header and three payload words between two item info records. */
#include <psz_net_ext.h>

s32 ItemInfoRec_Equals(ItemInfoRec *lhs, ItemInfoRec *rhs)
{
    ItemTag4 local_tag;
    s32 word_idx;
    s32 is_equal;

    local_tag = rhs->header;
    is_equal = local_tag.bytes[0] == lhs->header.bytes[0]
        && local_tag.bytes[1] == lhs->header.bytes[1]
        && local_tag.bytes[2] == lhs->header.bytes[2]
        && local_tag.bytes[3] == lhs->header.bytes[3];
    for (word_idx = 0; word_idx < 3; word_idx++)
        is_equal &= rhs->words[word_idx] == lhs->words[word_idx];
    return is_equal;
}
