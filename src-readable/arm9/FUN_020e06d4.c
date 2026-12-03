// FUN_020e06d4 - readable. matched: src/arm9/FUN_020e06d4.c
/* Select the Nintendo Authentication Server URL by environment index. */
#include "psz_upper_v4.h"

void DwcAuth_SelectServer(s32 server_id)
{
    switch (server_id) {
    case DWC_AUTH_SERVER_TEST:
        Upper4_DwcAuth_SetServer(g_DwcNasTestUrl);
        break;
    case DWC_AUTH_SERVER_DEV:
        Upper4_DwcAuth_SetServer(g_DwcNasDevUrl);
        break;
    case DWC_AUTH_SERVER_RELEASE:
        Upper4_DwcAuth_SetServer(g_DwcNasReleaseUrl);
        break;
    }
}
