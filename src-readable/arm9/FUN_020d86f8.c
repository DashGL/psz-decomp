// FUN_020d86f8 - readable. matched: src/arm9/FUN_020d86f8.c
/* Handle GameSpy ServerList events (add, update, delete, complete, error, public IP) and forward to the browser callback. */
#include "psz_arm9_final_d.h"

void FdSb_BrowserListCallback(FdSbServerList *list, u32 event_kind, FdSbServerFull *server, FdSbBrowser *browser)
{
    switch (event_kind) {
    case 0:
        browser->browser_cb(browser, 0, server, browser->cb_instance);
        if ((server->flags & 3) && (server->flags & 0x40))
            break;
        if (server->flags & 0x2c)
            break;
        if (browser->dont_update)
            break;
        {
            int query_mode;
            if (server->flags2 & 1) {
                if (!browser->nocleanup || !browser->lan_browse)
                    query_mode = 1;
                else
                    query_mode = 0;
            } else
                query_mode = 2;
            if (list->backend_options & 0x80)
                FdSb_QueryEngineQueueServer(browser, server, 0, query_mode, 1);
            else
                FdSb_QueryEngineQueueServer(browser, server, 0, query_mode, 0);
        }
        break;
    case 1:
        if ((server->flags & 0x43) == 0)
            browser->browser_cb(browser, 2, server, browser->cb_instance);
        else
            browser->browser_cb(browser, 1, server, browser->cb_instance);
        break;
    case 2:
        if (server->flags & 0x2c)
            FdSb_RemoveServerFromQuery(browser, server);
        browser->browser_cb(browser, 3, server, browser->cb_instance);
        break;
    case 3:
        if (browser->max_servers)
            FdSb_ServerListSetLimit(list, browser->max_servers, server);
        if (FdGs_DArrayLength(list->servers) && browser->query_list_active)
            break;
        browser->browser_cb(browser, 4, 0, browser->cb_instance);
        break;
    case 5:
        browser->browser_cb(browser, 5, 0, browser->cb_instance);
        break;
    case 6:
        FdSb_QueryEngineSetPublicIp(browser, browser->my_public_ip);
        break;
    case 4:
    case 7:
        break;
    }
    if (server && server->public_ip == browser->target_ip && server->public_port == browser->target_port)
        browser->target_ip = 0;
}
