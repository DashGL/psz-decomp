// FUN_020c7c7c - readable. matched: src/arm9/FUN_020c7c7c.c
/* Start a GameSpy service availability UDP probe for the given game name. */
#include "psz_upper_v7.h"

void GsAvail_StartCheck(const char *game_name)
{
    char host_buf[0x40];
    s32 has_override;
    Upper7_StrCpy(g_GsAvailGameName, game_name);
    g_GsAvailCheckState.socket = -1;
    GsSocket_Startup();
    has_override = g_GsAvailHostOverride[0];
    if (!has_override)
        Upper7_SPrintf(host_buf, g_GsAvailHostFmt, game_name);
    if (GsSocket_ResolveAddr(UPPER7_SELECT(has_override, UPPER7_TO_CONST_CHAR_PTR(g_GsAvailHostOverride), host_buf), GS_AVAIL_PORT, g_GsAvailCheckAddr)) {
        s32 sock_fd = GsSocket_Create(GS_SOCK_AF_INET, GS_SOCK_DGRAM, 0);
        g_GsAvailCheckState.socket = sock_fd;
        if (sock_fd != -1) {
            s32 name_len;
            g_GsAvailCheckState.pkt_type = GS_AVAIL_PKT_TYPE;
            name_len = Upper7_StrLen(game_name);
            Upper7_MemCpy(g_GsAvailCheckState.pkt_gamename, game_name, name_len + 1);
            g_GsAvailCheckState.packet_len = name_len + 6;
            GsAvail_SendCheckPacket();
            g_GsAvailCheckState.retry_count = 0;
        }
    }
}
