// FUN_02069898 - readable. matched: src/arm9/FUN_02069898.c
/* Enqueue an ARM7 sound command to write a player parameter field of given byte size. */
#include <psz_nns_g3d.h>

void SND_PushPlayerParamCmd(u32 player_no, u32 field_offset, u32 field_val, s32 field_size)
{
    SND_PushCommand(SND_CMD_PLAYER_PARAM, player_no, field_offset, field_val, field_size);
}
