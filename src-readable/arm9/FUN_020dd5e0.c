// FUN_020dd5e0 - readable. matched: src/arm9/FUN_020dd5e0.c
/* Populate a temporary DWC login ID from console identity and an LCG-mixed hardware entropy password. */
#include "psz_upper_v9.h"

void DwcAcc_CreateTempLoginId(void *login_id)
{
    DwcAccTempIdFrame frame;
    OS_GetLowEntropyData(frame.entropy);
    {
        u32 idx = 1;
        u32 *word_ptr = &frame.entropy[1];
        do {
            u32 mixed = *word_ptr ^ *(word_ptr - 1);
            idx++;
            *word_ptr++ = mixed;
        } while (idx < DWC_ACC_ENTROPY_WORDS);
    }
    {
        u64 seed = frame.entropy[DWC_ACC_ENTROPY_WORDS - 1];
        Dwc_GetConsoleIdentity(frame.console_id);
        if (frame.console_id[4])
            DwcAcc_SetUserId(login_id, frame.console_id[0], frame.console_id[1]);
        else
            DwcAcc_SetUserId(login_id, frame.console_id[2], frame.console_id[3]);
        DwcAcc_SetPassword(login_id, UPPER9_LCG_HASH32(seed));
        DwcAcc_SetLoginFlag(login_id, 1);
    }
}
