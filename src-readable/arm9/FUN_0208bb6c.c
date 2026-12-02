// FUN_0208bb6c - readable. matched: src/arm9/FUN_0208bb6c.c
/* Classify an item descriptor into its equipment/action group ID (0..3). */
#include <psz_net.h>

s32 ItemDesc_GetEquipGroup(s32 unused_ctx, ItemDescHeader *desc)
{
    switch (desc->category) {
    case 0:
        if (desc->sub_kind == 0x11)
            return 2;
        return 1;
    case 1:
    case 2:
        return 2;
    case 3:
        switch (desc->sub_kind) {
        case 0:
        case 2:
            return 0;
        case 1:
        case 3:
        default:
            return 3;
        }
    }
    return 3;
}
