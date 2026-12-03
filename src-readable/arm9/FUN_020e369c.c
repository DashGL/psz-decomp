// FUN_020e369c - readable. matched: src/arm9/FUN_020e369c.c
/* Read an integer attribute from a ServerBrowser server record by index. */
#include "psz_upper_v6.h"

s32 DwcMatch_GetServerIntKey(s32 server_idx, const char *key_name, s32 default_val)
{
    if (Upper6_DwcMatch_GetCtrl() == 0 || Upper6_DwcError_HasError())
        return default_val;
    {
        void *server_rec = Upper6_Sb_GetServer(Upper6_DwcMatch_GetCtrl()->sb_handle, server_idx);
        if (server_rec)
            default_val = Upper6_Sb_ServerGetIntValue(server_rec, key_name, default_val);
    }
    return default_val;
}
