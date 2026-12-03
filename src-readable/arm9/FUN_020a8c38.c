// FUN_020a8c38 - readable. matched: src/arm9/FUN_020a8c38.c
/* Check whether an item is accepted as food for a Mag's current evolution family (0..11). */
#include "psz_game_v10.h"

int Mag_CanFeedItem(const G10MagRecord *mag, const G10ItemKey *item)
{
    int accepted = 0;

    switch ((G10_AS_INT(mag->stage_word) & 0xf00) >> 8) {
    case 0:
    case 1:
    case 2: {
        int is_weapon = 0;
        if (G10_ItemCheckCatByVal(*item, 0)) {
            int in_range;
            if (G10_AS_INT(item->bytes[1]) >= 1 && G10_AS_INT(item->bytes[1]) <= 7)
                in_range = 1;
            else
                in_range = 0;
            if (in_range)
                is_weapon = 1;
        }
        if (is_weapon)
            accepted = 1;
        else {
            int is_disk_low = 0;
            int is_sub3 = 0;
            if (G10_ItemCheckCatByVal(*item, 3) && G10_ItemCheckSubByVal(*item, 3))
                is_sub3 = 1;
            if (is_sub3 && G10_AS_INT(item->bytes[2]) < 19)
                is_disk_low = 1;
            if (is_disk_low)
                accepted = 1;
        }
        break;
    }
    case 3:
    case 4:
    case 5: {
        if (G10_ItemCheckCatByVal(*item, 1))
            accepted = 1;
        else if (G10_ItemCheckCatByVal(*item, 3)) {
            void *entry = G10_ItemGetEntryByVal(*item);
            if (entry && G10_ItemEntryHasFlag(entry, 0x800))
                accepted = 1;
        }
        break;
    }
    case 6:
    case 7:
    case 8: {
        int is_rod = 0;
        if (G10_ItemCheckCatByVal(*item, 0)) {
            int in_range;
            if (G10_AS_INT(item->bytes[1]) >= 14 && G10_AS_INT(item->bytes[1]) <= 16)
                in_range = 1;
            else
                in_range = 0;
            if (in_range)
                is_rod = 1;
        }
        if (is_rod)
            accepted = 1;
        else {
            int is_disk_high = 0;
            int is_sub3 = 0;
            if (G10_ItemCheckCatByVal(*item, 3) && G10_ItemCheckSubByVal(*item, 3))
                is_sub3 = 1;
            if (is_sub3 && G10_AS_INT(item->bytes[2]) >= 19)
                is_disk_high = 1;
            if (is_disk_high)
                accepted = 1;
        }
        break;
    }
    case 9:
    case 10:
    case 11:
        accepted = 1;
        break;
    }
    return accepted;
}
