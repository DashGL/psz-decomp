// FUN_0209c034 - readable. matched: src/arm9/FUN_0209c034.c
/* Roll a dropped item's element, attribute percent bitmask slots, and tier nibble from the item roll table. */
#include "psz_game_v8.h"

void ItemGen_RollDropStats(void *unused_ctx, u32 *item_words, int roll_mode)
{
    G8ItemParamRow *row = G8ItemParam_Lookup(item_words);
    int elem_grade, attr_mask, attr_count, slot_idx;
    u32 rolled_val;
    if (!row)
        return;
    elem_grade = row->elem_packed >> 5;
    rolled_val = row->elem_packed & 31;
    if (rolled_val == 21)
        rolled_val = G8ItemRoll_PickElement(g_G8ItemRollTable, &elem_grade, roll_mode);
    item_words[2] = (item_words[2] & 0xfffc1fffu) | (G8_AS_U8(rolled_val) << 13);
    item_words[2] = (item_words[2] & 0xfffff1ffu) | (G8_AS_U32(elem_grade) << 9);
    attr_mask = 0;
    attr_count = G8ItemRoll_PickAttrMask(g_G8ItemRollTable, &attr_mask);
    slot_idx = 0;
    while (attr_mask) {
        if (attr_mask & 1) {
            rolled_val = G8ItemRoll_PickAttrValue(g_G8ItemRollTable, attr_count, roll_mode);
            switch (slot_idx + 1) {
            case 1:
                item_words[1] = (item_words[1] & G8_ATTR_SLOT_NATIVE_MASK) | (G8_AS_U32(G8_AS_U8(rolled_val)) << 18);
                break;
            case 2:
                item_words[1] = (item_words[1] & G8_ATTR_SLOT_BEAST_MASK) | (G8_AS_U32(G8_AS_U8(rolled_val)) << 11);
                break;
            case 3:
                item_words[1] = (item_words[1] & G8_ATTR_SLOT_MACHINE_MASK) | (G8_AS_U32(G8_AS_U8(rolled_val)) << 4);
                break;
            case 4:
                item_words[2] = (item_words[2] & 0x01ffffffu) | (G8_AS_U32(G8_AS_U8(rolled_val)) << 25);
                break;
            case 5:
                item_words[2] = (item_words[2] & G8_ATTR_SLOT_NATIVE_MASK) | (G8_AS_U32(G8_AS_U8(rolled_val)) << 18);
                break;
            }
        }
        slot_idx++;
        attr_mask >>= 1;
    }
    rolled_val = row->tier_nibble;
    if (rolled_val == 4)
        rolled_val = G8Rand_NextRange(4);
    item_words[1] = (item_words[1] & ~15u) | (rolled_val & 15);
}
