// FUN_02096c84 - readable. matched: src/arm9/FUN_02096c84.c
/* Copy the two signed tag bytes of a FieldChatTag record. */
#include <psz_world_fx.h>

void FieldChatTag_Copy(FieldChatTag *dst_tag, const FieldChatTag *src_tag)
{
    dst_tag->category = src_tag->category;
    dst_tag->sub_id = src_tag->sub_id;
}
