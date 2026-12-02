// FUN_02069510 - readable. matched: src/arm9/FUN_02069510.c
/* Enqueue an ARM7 sound command to prepare a sequence player with sequence and bank data. */
#include <psz_nns_g3d.h>

void SND_PrepareSeq(u32 player_no, u32 seq_base, u32 seq_offset, s32 bank_addr)
{
    SND_PushCommand(SND_CMD_PREPARE_SEQ, player_no, seq_base, seq_offset, bank_addr);
}
