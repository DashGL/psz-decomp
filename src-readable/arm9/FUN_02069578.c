// FUN_02069578 - readable. matched: src/arm9/FUN_02069578.c
/* Enqueue a 16-bit player parameter update for sequence player pan/volume offset 6. */
#include <psz_nns_g3d.h>

void SND_SetPlayerPan(u32 player_no, u32 pan_val)
{
    SND_PushPlayerParamCmd(player_no, SND_PLAYER_PARAM_PAN_OFF, pan_val, SND_PLAYER_PARAM_PAN_SIZE);
}
