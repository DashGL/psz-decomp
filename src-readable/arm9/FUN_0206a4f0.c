// FUN_0206a4f0 - readable. matched: src/arm9/FUN_0206a4f0.c
/* Iterate instruments (direct, drum-set, and key-split records) in an SND bank using cursor state. */
#include "psz_arm_tail_v1.h"

u32 SND_GetNextInstData(u32 bank_addr, u32 out_addr, At1SndInstCursor *cursor)
{
    u32 entry_word, offset, region_idx;
    int inst_type;

    while (cursor->inst_index < AT1_SND_INST_COUNT(bank_addr)) {
        entry_word = AT1_SND_INST_WORD(bank_addr, cursor->inst_index);
        inst_type = entry_word & 255;
        *AT1_U8_PTR(out_addr) = AT1_U8(entry_word);
        offset = entry_word >> 8;
        switch (inst_type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            AT1_SND_COPY_INST5(out_addr, bank_addr + offset);
            ++cursor->inst_index;
            return 1;
        case 16: {
            u8 *drum = AT1_U8_PTR(bank_addr + offset);
            while (cursor->sub_index < AT1_U32(drum[1]) - drum[0] + 1) {
                AT1_SND_COPY_INST6(out_addr, drum + 2 + 12 * cursor->sub_index);
                ++cursor->sub_index;
                return 1;
            }
            break;
        }
        case 17: {
            u8 *split = AT1_U8_PTR(bank_addr + offset);
            while (cursor->sub_index < 8) {
                region_idx = cursor->sub_index;
                if (!split[region_idx])
                    break;
                AT1_SND_COPY_INST6(out_addr, split + 8 + 12 * region_idx);
                ++cursor->sub_index;
                return 1;
            }
            break;
        }
        }
        ++cursor->inst_index;
        cursor->sub_index = 0;
    }
    return 0;
}
