// FUN_020c4b78 - readable. matched: src/arm9/FUN_020c4b78.c
/* Allocate and initialize a save-card workspace, verify save slot 0 (and slot 1 if ok), and free. */
#include "psz_upper_v7.h"

s32 CardSave_VerifyBothSlots(void)
{
    s32 verify_rc;
    UpperCardSlotEntry *slot_ptr;
    UpperCardSlotEntry *slot_end;
    UpperCardWorkspace *work_buf = psz_new(UPPER_CARD_WORK_SIZE);
    if (work_buf) {
        work_buf->header_a = 0;
        work_buf->header_b = 0;
        slot_ptr = work_buf->slots;
        slot_end = work_buf->slots + 64;
        do {
            slot_ptr->tag_a = 0;
            slot_ptr->tag_b = 0;
            CardSubRec_Init(slot_ptr->sub_rec);
            slot_ptr->byte_a = 0;
            slot_ptr->byte_b = 0;
            slot_ptr->byte_c = 0;
            slot_ptr->byte_d = 0;
            slot_ptr->half_a = 0;
            slot_ptr->half_b = 0;
            slot_ptr->word_a = 0;
            slot_ptr->word_b = 0;
            slot_ptr->tag_a = 0;
            slot_ptr->tag_b = 0;
            CardSubRec_Reset(slot_ptr->sub_rec);
            slot_ptr++;
        } while (slot_ptr < slot_end);
    }
    MI_CpuFill8(work_buf, 0, UPPER_CARD_WORK_SIZE);
    verify_rc = CardSave_VerifySlot(0, work_buf);
    if (verify_rc == 1)
        verify_rc = CardSave_VerifySlot(1, work_buf);
    psz_delete(work_buf);
    return verify_rc;
}
