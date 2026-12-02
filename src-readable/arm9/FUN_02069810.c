// FUN_02069810 - readable. matched: src/arm9/FUN_02069810.c
/* Enqueue an ARM7 sound command to configure left and right mixer output selectors. */
#include <psz_nns_g3d.h>

void SND_SetOutputSelector(u32 left_out, u32 right_out)
{
    SND_PushCommand(SND_CMD_SET_OUTPUT_SEL, left_out, right_out, 0, 0);
}
