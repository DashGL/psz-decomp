// FUN_020df080 - readable. matched: src/arm9/FUN_020df080.c
/* Parse an http:// or https:// URL into a DWC HTTP context's host, path, port, and SSL flag. */
#include "psz_arm9_final_d.h"

#pragma opt_common_subs off
#pragma opt_loop_invariants off

int FdDwcHttp_ParseUrl(FdDwcHttpCtx *http, const char *url)
{
    char *port_str = 0;
    char *pos, *path_ptr;

    if (FdCrt_StrLen(url) >= 0x100)
        return 0;
    crt_strncpy(http->url_buf, url, 0x100);
    if (FdCrt_StrLen(url) != FdCrt_StrLen(http->url_buf))
        return 0;
    if (FdCrt_StrStr(http->url_buf, FdDwcHttp_PrefixHttpDat)) {
        http->host_ptr = http->url_buf + 7;
        http->use_ssl = FD_AS_INT(port_str);
        http->port = 80;
    } else {
        pos = FdCrt_StrStr(http->url_buf, FdDwcHttp_PrefixHttpsDat);
        if (!pos)
            return 0;
        http->host_ptr = pos + 8;
        http->use_ssl = 1;
        http->port = 443;
    }
    pos = FdCrt_StrStr(http->host_ptr, FdDwcHttp_ColonDat);
    if (pos) {
        port_str = pos + 1;
        *pos = 0;
    }
    pos = FdCrt_StrStr(http->host_ptr, FdDwcHttp_SlashDat);
    if (!pos)
        path_ptr = 0;
    else {
        *pos = 0;
        path_ptr = pos + 1;
    }
    http->path_ptr = path_ptr;
    if (port_str)
        http->port = FD_AS_U16(FdCrt_Atoi(port_str));
    return 1;
}
