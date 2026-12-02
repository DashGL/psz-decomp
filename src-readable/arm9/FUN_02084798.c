// FUN_02084798 - readable. matched: src/arm9/FUN_02084798.c
/* Look up a 7-byte Photon Art entry by weapon category (1..16) and variant (1..3). */
#include <psz_item.h>

#define g_WeaponPATable   G_020F3250
#define g_WeaponPADefault G_020F33A0
extern u8 G_020F3250[];
extern u8 G_020F33A0[];

void *Weapon_GetPhotonArtEntry(int category, int variant)
{
    int idx;

    if (!category || category == WEAPON_TYPE_COUNT)
        return g_WeaponPADefault;
    idx = (variant - 1) + 3 * (category - 1);
    if (idx < 0 || idx >= 50)
        idx = 0;
    return g_WeaponPATable + 7 * idx;
}
