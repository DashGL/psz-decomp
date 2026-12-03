// FUN_020e8444 - readable. matched: src/arm9/FUN_020e8444.c
/* Verify required matchmaking keys exist on a ServerBrowser record and return its PID. */
#include "psz_upper_v6.h"

s32 DwcMatch_ValidateServerKeys(void *server_rec)
{
    if (Upper6_Sb_ServerGetIntValue(server_rec, g_DwcKeyMaxPlayers, -1) == -1)
        return 0;
    if (Upper6_Sb_ServerGetIntValue(server_rec, g_DwcKeyNumPlayers, -1) == -1)
        return 0;
    if (Upper6_Sb_ServerGetIntValue(server_rec, g_DwcKeyMatchType, -1) == -1)
        return 0;
    if (Upper6_Sb_ServerGetIntValue(server_rec, g_DwcKeyReserved, -1) == -1) {
        if (Upper6_Sb_ServerGetIntValue(server_rec, g_DwcKeyReserved, 0) == 0)
            return 0;
    }
    if (Upper6_Sb_ServerGetIntValue(server_rec, g_DwcKeyProtoVer, -1) == -1)
        return 0;
    return Upper6_Sb_ServerGetIntValue(server_rec, g_DwcKeyPid, 0);
}
