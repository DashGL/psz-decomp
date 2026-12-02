// FUN_02094520 - readable. matched: src/arm9/FUN_02094520.c
/* Write field_val into packed bitfield slot field_idx (1..5, layout B) of a QuestPackedState. */
#include <psz_msg_ui.h>

void QuestPackedState_SetFieldB(QuestPackedState *packed_state, u32 field_idx, int field_val)
{
    switch (field_idx) {
    case 0:
        break;
    case 1:
        packed_state->bits_lo = (packed_state->bits_lo & QUEST_PACK_B_MASK_1) | (field_val << 15);
        break;
    case 2:
        packed_state->bits_lo = (packed_state->bits_lo & QUEST_PACK_B_MASK_2) | (field_val << 8);
        break;
    case 3:
        packed_state->bits_lo = (packed_state->bits_lo & QUEST_PACK_B_MASK_3) | (field_val << 1);
        break;
    case 4:
        packed_state->bits_hi = (packed_state->bits_hi & QUEST_PACK_HI_MASK_4) | (field_val << 25);
        break;
    case 5:
        packed_state->bits_hi = (packed_state->bits_hi & QUEST_PACK_HI_MASK_5) | (field_val << 18);
        break;
    }
}
