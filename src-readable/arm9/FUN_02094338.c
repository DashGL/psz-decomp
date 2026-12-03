// FUN_02094338 - readable. matched: src/arm9/FUN_02094338.c
/* Decode a preset item byte descriptor (weapon, armor, unit, consumable, or disk) into a 16-byte item record. */
#include "psz_game_v10.h"

void ItemRecord_BuildFromPreset(G10ItemRecord *out_rec, const u8 *preset)
{
    G10ItemRecord rec;
    int idx, val;

    rec.key.bytes[0] = G10_ITEM_EMPTY_BYTE;
    rec.key.bytes[1] = G10_ITEM_EMPTY_BYTE;
    rec.key.bytes[2] = G10_ITEM_EMPTY_BYTE;
    rec.key.bytes[3] = G10_ITEM_EMPTY_BYTE;
    for (idx = 0; idx < 3; ++idx)
        rec.words[idx] = 0;
    switch (preset[1]) {
    case 0:
        rec.key.bytes[0] = 0;
        rec.key.bytes[1] = preset[2];
        rec.key.bytes[2] = preset[4];
        rec.key.bytes[3] = preset[3];
        G10_ItemSetWeaponAttr(&rec, 1, preset[5]);
        G10_ItemSetWeaponAttr(&rec, 2, preset[6]);
        G10_ItemSetWeaponAttr(&rec, 3, preset[7]);
        G10_ItemSetWeaponAttr(&rec, 4, preset[8]);
        G10_ItemSetWeaponAttr(&rec, 5, preset[9]);
        val = preset[10];
        rec.words[1] = (rec.words[1] & 0xfffc1fff) | (val << 13);
        if (val > 0)
            rec.words[1] = (rec.words[1] & 0xfffff1ff) | 512;
        rec.words[0] = (rec.words[0] & ~15) | (preset[11] & 15);
        break;
    case 1:
        rec.key.bytes[0] = 1;
        rec.key.bytes[1] = preset[2];
        rec.key.bytes[2] = preset[4];
        rec.key.bytes[3] = preset[3];
        G10_ItemSetArmorAttr(&rec, 1, preset[5]);
        G10_ItemSetArmorAttr(&rec, 2, preset[6]);
        G10_ItemSetArmorAttr(&rec, 3, preset[7]);
        G10_ItemSetArmorAttr(&rec, 4, preset[8]);
        G10_ItemSetArmorAttr(&rec, 5, preset[9]);
        val = preset[10];
        if (val > G10_ITEM_ARMOR_MAX_SLOTS)
            val = G10_ITEM_ARMOR_MAX_SLOTS;
        rec.words[0] = (rec.words[0] & 0xfe3fffff) | (val << 22);
        break;
    case 2:
        rec.key.bytes[0] = 2;
        rec.key.bytes[1] = preset[2];
        rec.key.bytes[2] = preset[3];
        rec.key.bytes[3] = 0;
        break;
    case 3:
        rec.key.bytes[0] = 3;
        rec.key.bytes[1] = preset[2];
        rec.key.bytes[2] = preset[3];
        rec.key.bytes[3] = 0;
        G10_ItemSetStackCount(&rec, G10_AS_S8(preset[0]));
        break;
    case 4:
        rec.key.bytes[0] = 3;
        rec.key.bytes[1] = 1;
        rec.key.bytes[2] = preset[2];
        rec.key.bytes[3] = 0;
        rec.words[0] = (rec.words[0] & 0xffc03fff) | (preset[3] << 14);
        break;
    }
    *out_rec = rec;
}
