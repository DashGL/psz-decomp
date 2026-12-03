// FUN_020dd9b8 - readable. matched: src/arm9/FUN_020dd9b8.c
/* Select the target DWC authentication server identifier. */
#include "psz_upper_v1.h"

void DwcAuth_SetServer(s32 server_id)
{
    g_DwcAuthServer[0] = server_id;
}
