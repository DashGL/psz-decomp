// FUN_02069870 - readable. matched: src/arm9/FUN_02069870.c
/* Enqueue an ARM7 sound command to configure hardware sound capture. */
#include <psz_nns_g3d.h>

void SND_SetCapture(u32 cap_no, u32 buf_addr, u32 len_words, s32 flags)
{
    SND_PushCommand(SND_CMD_SET_CAPTURE, cap_no, buf_addr, len_words, flags);
}
