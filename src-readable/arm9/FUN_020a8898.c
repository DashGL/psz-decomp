// FUN_020a8898 - readable. matched: src/arm9/FUN_020a8898.c
//
// Computes the four Mag feeding stat deltas (Power, Guard, Hit, Mind) for a
// given item key and Mag evolution grade by classifying the item's category,
// subtype, and rarity rank into the feed lookup table.

#include "psz_arm9_final_c.h"

#pragma always_inline on

static inline bool mag_in_range(int val, int lo, int hi)
{
    return FC_SELECT_BOOL(val >= lo && val <= hi);
}

static inline int item_get_primary_heal(FcItemDefHdr *rec)
{
    u16 flags = rec->flags;
    if (flags & 0x8000) {
        if (!(flags & 0x1000))
            return FC_ItemGetPrimaryStat(rec, 0x1000);
    } else if (flags & 0x4000)
        return 0x1000;
    else if (flags & 0x2000)
        return 0x800;
    return 0;
}

static inline int item_get_secondary_heal(FcItemDefHdr *rec)
{
    u16 flags = rec->flags;
    if ((flags & 0x8000) && (flags & 0x1000))
        return FC_ItemGetPrimaryStat(rec, 0x1000);
    return 0;
}

#ifdef __cplusplus
extern "C" {
#endif

int Mag_GetFeedStatDeltas(int *out_pow, int *out_grd, int *out_hit, int *out_mnd,
                          const FcItemKey *item, int grade)
{
    s8 deltas[4];
    FcItemKey k0, k1, k2, k3, k4, k5, k6, k7;
    int matched = 0;
    int feed_kind = 22;
    int rank = 0;
    int secondary;

    k0 = *item;
    if (FC_ItemCheckCategory(&k0, 0)) {
        FcWeaponDef *rec;
        k1 = *item;
        rec = FC_WeaponDefFind(&k1);
        if (rec) {
            int sub;
            rank = (rec->rarity_bits >> 11) + 1;
            sub = item->bytes[1];
            if (mag_in_range(sub, 1, 7))
                feed_kind = 0;
            else if (mag_in_range(sub, 8, 13))
                feed_kind = 1;
            else if (mag_in_range(sub, 14, 16))
                feed_kind = 2;
        }
    } else {
        k2 = *item;
        if (FC_ItemCheckCategory(&k2, 1)) {
            FcArmorDef *rec;
            k3 = *item;
            rec = FC_ArmorDefFind(&k3);
            if (rec) {
                feed_kind = 3;
                rank = rec->rank + 1;
            }
        } else {
            k4 = *item;
            if (FC_ItemCheckCategory(&k4, 2)) {
                FcUnitDef8 *rec;
                k5 = *item;
                rec = FC_UnitDefFind(&k5);
                if (rec) {
                    feed_kind = 4;
                    rank = rec->rank + 1;
                }
            } else {
                k6 = *item;
                if (FC_ItemCheckCategory(&k6, 3)) {
                    FcItemDefHdr *rec;
                    k7 = *item;
                    rec = FC_ItemDefFind(&k7);
                    if (rec) {
                        int sub = item->bytes[2];
                        rank = rec->rank + 1;
                        switch (item->bytes[1]) {
                        case 0:
                            if (FC_AS_UINT(sub - 9) <= 2)
                                feed_kind = 8;
                            else {
                                int primary = item_get_primary_heal(rec);
                                secondary = item_get_secondary_heal(rec);
                                if (FC_ItemHasFlagBit(rec, 0x800) || FC_ItemHasFlagBit(rec, 0x1000))
                                    feed_kind = 7;
                                else if (primary > 0)
                                    feed_kind = 5;
                                else if (secondary > 0)
                                    feed_kind = 6;
                            }
                            break;
                        case 1:
                            feed_kind = 9;
                            break;
                        case 2:
                            feed_kind = 8;
                            break;
                        case 3:
                            if (sub < 19)
                                feed_kind = 12;
                            else if (sub <= 35)
                                feed_kind = 11;
                            break;
                        case 4:
                            feed_kind = 10;
                            break;
                        case 5:
                            feed_kind = sub + 13;
                            break;
                        case 6:
                            break;
                        }
                    }
                }
            }
        }
    }

    if (feed_kind < 22 && rank > 0) {
        if (grade < 5)
            rank += 3 - grade;
        if (FC_MagLookupFeedDeltas(deltas, feed_kind, rank)) {
            *out_pow = deltas[0];
            *out_grd = deltas[1];
            *out_hit = deltas[2];
            *out_mnd = deltas[3];
            matched = 1;
        }
    }
    return matched;
}

#ifdef __cplusplus
}
#endif
