// FUN_02069590 - readable. matched: src/arm9/FUN_02069590.c
/* Enqueue an 8-bit player parameter update for sequence player tempo/priority offset 4. */
#include <psz_nns_g3d.h>

void SND_SetPlayerTempoRatio(u32 player_no, u32 tempo_ratio)
{
    SND_PushPlayerParamCmd(player_no, SND_PLAYER_PARAM_TEMPO_OFF, tempo_ratio, SND_PLAYER_PARAM_TEMPO_SIZE);
}
