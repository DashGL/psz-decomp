// FUN_02099b68 - readable. matched: src/arm9/FUN_02099b68.c
/* Load an NPC equipment slot entry and pack its five attribute percentages into the output item words. */
#include <psz_ui_v7.h>

s32 NpcDataStore_BuildEquipItem(NpcEquipTableHolder *holder, u32 *out_item, s32 equip_idx)
{
    s32 attrs[NPC_EQUIP_ATTR_COUNT];

    if (!holder->equip_table_base)
        return 0;
    if (equip_idx >= 0 && equip_idx < NPC_EQUIP_SLOT_MAX) {
        NpcEquipRecord *attr_rec;

        EquipItem_Init(out_item);
        EquipItem_CopyFromPtr(out_item, holder->equip_table_base + ((equip_idx + (equip_idx << 2)) << 2));
        attr_rec = EquipItem_GetAttrRecord(out_item);
        if (attr_rec) {
            s32 slot_idx;

            attrs[1] = attr_rec->native_pct;
            attrs[2] = attr_rec->beast_pct;
            attrs[3] = attr_rec->machine_pct;
            attrs[4] = attr_rec->dark_pct;
            attrs[5] = attr_rec->hit_pct;
            for (slot_idx = 0; slot_idx < NPC_EQUIP_ATTR_COUNT; slot_idx++) {
                s32 attr_val = attrs[slot_idx];
                switch (slot_idx) {
                case 1:
                    out_item[1] = (out_item[1] & 0xffc07fffu) | (attr_val << 15);
                    break;
                case 2:
                    out_item[1] = (out_item[1] & 0xffff80ffu) | (attr_val << 8);
                    break;
                case 3:
                    out_item[1] = (out_item[1] & ~0xfeu) | (attr_val << 1);
                    break;
                case 4:
                    out_item[2] = (out_item[2] & 0x01ffffffu) | (attr_val << 25);
                    break;
                case 5:
                    out_item[2] = (out_item[2] & 0xfe03ffffu) | (attr_val << 18);
                    break;
                }
            }
            return 1;
        }
    }
    return 0;
}
