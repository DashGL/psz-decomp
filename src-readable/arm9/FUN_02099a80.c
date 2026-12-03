// FUN_02099a80 - readable. matched: src/arm9/FUN_02099a80.c
/* Populate an item record from table[category][slot], clamp its tier nibble, and pack element bits from item params. */
#include "psz_game_v8.h"

int ItemTable_BuildSlotItem(G8ItemTableOwner *owner, G8GeneratedItem *dst_item, int category, int slot_idx)
{
    G8ItemParamRow *row;
    if (!owner->entry_table)
        return 0;
    if (category >= 0 && category < 5 && slot_idx >= 0 && slot_idx < 3) {
        G8PartySub_ResetBC(dst_item);
        G8Item_CopyFromCode(dst_item, &owner->entry_table[category * 3 + slot_idx]);
        row = G8ItemParam_Lookup(dst_item);
        if (row) {
            dst_item->attr_lo.u_val = (dst_item->attr_lo.u_val & ~0x0fu) | (row->tier_nibble & 0x0f);
            if (G8_AS_S32(dst_item->attr_lo.u_val & 0x0f) < 1 || G8_AS_S32(dst_item->attr_lo.u_val & 0x0f) >= 4)
                dst_item->attr_lo.s_val = (dst_item->attr_lo.s_val & ~0x0f) | 1;
            if ((category == 2 || category == 3) && dst_item->b1 == 11) {
                G8VolSessionDesc5 snap;
                G8StageSessionInfo *session = g_G8StageSessionInfo;
                s32 mode_word = session->state_words[0];
                snap.w[1] = session->state_words[1];
                snap.w[0] = mode_word;
                snap.w[2] = session->state_words[2];
                snap.w[3] = session->state_words[3];
                snap.w[4] = session->state_words[4];
                if (mode_word != 4)
                    dst_item->attr_lo.u_val = (dst_item->attr_lo.u_val & ~0x0fu) | 2;
                else
                    dst_item->attr_lo.u_val = (dst_item->attr_lo.u_val & ~0x0fu) | 3;
            }
            dst_item->attr_hi = (dst_item->attr_hi & 0xfffc1fffu) | ((row->elem_packed & 31) << 13);
            dst_item->attr_hi = (dst_item->attr_hi & 0xfffff1ffu) | ((row->elem_packed >> 5) << 9);
            return 1;
        }
    }
    return 0;
}
