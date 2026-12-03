// FUN_020d88d8 - readable. matched: src/arm9/FUN_020d88d8.c
/* Allocate and initialize an SbServerBrowser along with its embedded server list and query engine. */
#include "psz_upper_v8.h"

SbServerBrowser *Sb_ServerBrowserNew(s32 game_name, s32 query_from, s32 secret_key, s32 max_conns, s32 max_updates, s32 query_ver, s32 skip_avail_check, void *callback, void *instance)
{
    SbServerBrowser *sb;
    if (!skip_avail_check && g_GsAvailabilityCheckOk != 1)
        return 0;
    sb = Gs_Malloc(SB_BROWSER_STRUCT_SIZE);
    if (!sb)
        return 0;
    sb->browser_cb = callback;
    sb->instance = instance;
    sb->disconnect_flag = 0;
    Sb_ServerListInit(sb->server_list_storage, game_name, query_from, secret_key, max_conns, skip_avail_check, Sb_ServerListCallback, sb);
    Sb_QueryEngineInit(&sb->query_engine, max_updates, query_ver, skip_avail_check, Sb_QueryEngineCallback, sb);
    return sb;
}
