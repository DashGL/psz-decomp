// FUN_0208b8a0 - readable. matched: src/arm9/FUN_0208b8a0.c
/* Copy a 4-byte item header locally and check whether its subtype byte matches the requested value. */
#include <psz_net_ext.h>

s32 ItemEntry_HasSubType(ItemEntryHeader *entry, s32 sub_type)
{
    ItemEntryHeader snapshot = *entry;

    return snapshot.sub_type == NET_EXT_U8(sub_type);
}
