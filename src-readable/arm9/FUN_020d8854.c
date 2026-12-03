// FUN_020d8854 - readable. matched: src/arm9/FUN_020d8854.c
/* Forward ServerBrowsing query engine events to the browser callback and clear pending server match. */
#include "psz_upper_v8.h"

void Sb_QueryEngineCallback(SbQueryEngine *qe, s32 event, SbServer *server, SbServerBrowser *sb)
{
    switch (event) {
    case 1:
        sb->browser_cb(sb, 2, server, sb->instance);
        break;
    case 0:
        sb->browser_cb(sb, 1, server, sb->instance);
        break;
    case 2:
        sb->browser_cb(sb, 4, server, sb->instance);
        break;
    case 3:
        sb->browser_cb(sb, 6, server, sb->instance);
        return;
    }
    if (server && server->public_ip == sb->pending_ip && server->public_port == sb->pending_port)
        sb->pending_ip = 0;
}
