// FUN_02045e30 - readable. matched: src/arm9/FUN_02045e30.c
// Computes the flat weapon model table index from category (1..16), tier (0..3), and sub_id using per-tier counts.

#include <psz_effect.h>

extern WeaponTierCounts g_WeaponTierCounts[];

u32 WeaponIdDB_GetTierFlatIndex(u32 category, u32 tier, u32 sub_id) {
    u32 flat_idx = sub_id;
    switch (tier) {
    case 0:
        flat_idx = sub_id;
        break;
    case 1:
        flat_idx = sub_id + g_WeaponTierCounts[category - 1].tier0;
        break;
    case 2:
        flat_idx = sub_id + (g_WeaponTierCounts[category - 1].tier0 + g_WeaponTierCounts[category - 1].tier1);
        break;
    case 3:
        flat_idx = sub_id + (g_WeaponTierCounts[category - 1].tier0 + g_WeaponTierCounts[category - 1].tier1 + g_WeaponTierCounts[category - 1].tier2);
        break;
    }
    return flat_idx;
}
