// FUN_020a7a54 - readable. matched: src/arm9/FUN_020a7a54.c
//
// Evaluates Mag nature shifts after feeding an item at level >= 60: tracks
// consecutive feedings of compatible weapon/armor types and switches the
// Mag's nature once five qualifying feeds accumulate.

#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

int Mag_CheckNatureShift(FcMagItem *mag, FcItemKey *fed_item)
{
    FcItemKey key_wpn, key_arm;
    int shifted = 0;
    int total_lv = FC_MagGetLevel(mag);
    int cur_nature = (mag->words[2] & 0xf00) >> 8;
    int next_nature;
    int is_melee = 0, is_gun = 0, is_tech = 0;
    int is_armor;

    key_wpn = *fed_item;
    if (FC_ItemCheckCategory(&key_wpn, 0)) {
        int sub_type = fed_item->bytes[1];
        is_melee = (sub_type >= 1 && sub_type <= 7);
        is_gun = (sub_type >= 8 && sub_type <= 13);
        is_tech = (sub_type >= 14 && sub_type <= 16);
    }

    key_arm = *fed_item;
    is_armor = FC_ItemCheckCategory(&key_arm, 1);

    next_nature = cur_nature;
    if (total_lv >= 60 && (next_nature % 3)) {
        switch (cur_nature) {
        case 1:
            if (is_tech || is_armor)
                next_nature = 2;
            break;
        case 2:
            if (is_melee || is_gun)
                next_nature = 1;
            break;
        case 4:
            if (is_gun || is_tech)
                next_nature = 5;
            break;
        case 5:
            if (is_melee || is_armor)
                next_nature = 4;
            break;
        case 7:
            if (is_gun || is_armor)
                next_nature = 8;
            break;
        case 8:
            if (is_melee || is_tech)
                next_nature = 7;
            break;
        case 10:
            if (is_melee || is_tech)
                next_nature = 11;
            break;
        case 11:
            if (is_gun || is_armor)
                next_nature = 10;
            break;
        }
    }

    if (cur_nature != next_nature) {
        int feed_cnt = ((mag->words[2] & 0xe0) >> 5) + 1;
        mag->uwords[2] = (mag->uwords[2] & ~0xe0) | (feed_cnt << 5);
        if (((mag->words[2] & 0xe0) >> 5) >= 5) {
            mag->uwords[2] = (mag->uwords[2] & ~0xf00) | (next_nature << 8);
            mag->uwords[2] &= ~0xe0;
            shifted = 1;
        }
    } else
        mag->words[2] &= ~0xe0;

    return shifted;
}

#ifdef __cplusplus
}
#endif
