// FUN_02084684 - readable. matched: src/arm9/FUN_02084684.c
/* Unpack a player's equipped weapon stats (18-byte record + 3x 5-bit PA values)
 * from their per-slot wpneqprm.zarc table into *out. */
#include <psz_item.h>

typedef struct WeaponEquipPacked {
    s16 power_base;
    s16 power_max;
    u16 equip_flags;
    u16 pa_bits;
    u8 attr_a;
    u8 attr_b;
    u8 attr_c;
    s8 mod_a;
    s8 mod_b;
    u8 attr_d;
    u8 attr_e;
    u8 attr_f;
    u16 extra_param;
} WeaponEquipPacked;

#define g_ItemSystem DAT_0211a500
extern ItemSystemState DAT_0211a500;
extern int FUN_02078188(int);

int ItemParamDB_GetPlayerWeaponEquip(int player_slot, const ItemDesc *desc, WeaponEquipStats *out)
{
    if (g_ItemSystem.param_db && FUN_02078188(player_slot)) {
        WeaponEquipParamHeader *hdr = RelResource_GetTable(&g_ItemSystem.param_db->slots[player_slot + 4]);
        if (hdr) {
            int tier = desc->tier;
            if (tier < ITEM_RARITY_TIER_COUNT) {
                const volatile WeaponEquipParamHeader *vhdr = hdr; /* note: keeps tier_offsets load order (measured) */
                int base = vhdr->tier_offsets[tier];
                int idx = base + desc->sub_id;

                if (idx < hdr->tier_offsets[tier + 1]) {
                    const WeaponEquipPacked *rec = (const WeaponEquipPacked *)(hdr->entries + idx * 0x12);
                    int i;

                    out->power_base = rec->power_base;
                    out->power_max = rec->power_max;
                    out->equip_flags = rec->equip_flags;
                    out->pa_bits = rec->pa_bits;
                    out->attr_a = rec->attr_a;
                    out->attr_b = rec->attr_b;
                    out->attr_c = rec->attr_c;
                    out->mod_a = rec->mod_a;
                    out->mod_b = rec->mod_b;
                    out->attr_d = rec->attr_d;
                    out->attr_e = rec->attr_e;
                    out->attr_f = rec->attr_f;
                    out->extra_param = rec->extra_param;
                    for (i = 0; i < 3; i++)
                        out->pa_values[i] = hdr->pa_table[(out->pa_bits >> (i * 5)) & 0x1f];
                    return 1;
                }
            }
        }
    }
    return 0;
}
