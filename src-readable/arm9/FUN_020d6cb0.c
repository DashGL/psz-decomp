// FUN_020d6cb0 - readable. matched: src/arm9/FUN_020d6cb0.c
/* Append server, player, and team QR2 key groups into the outgoing response buffer. */
#include "psz_upper_v5.h"

void Qr2_BuildFullKeyList(void *rec, void *buf, s32 server_keys, s32 server_count, s32 player_keys, s32 player_count, s32 team_keys, s32 team_count)
{
    Qr2_AppendKeyGroup(rec, buf, QR2_KEY_TYPE_SERVER, server_keys, server_count);
    Qr2_AppendKeyGroup(rec, buf, QR2_KEY_TYPE_PLAYER, player_keys, player_count);
    Qr2_AppendKeyGroup(rec, buf, QR2_KEY_TYPE_TEAM, team_keys, team_count);
}
