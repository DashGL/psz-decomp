// FUN_0205aa34 - readable. matched: src/arm9/FUN_0205aa34.c
/* NitroSDK FS_UnloadOverlay: look up overlay metadata and unload its image. */
#include <nitro_sdk.h>

int FS_UnloadOverlay(u32 target, u32 id)
{
    FSOverlayInfo info;

    if (!FS_LoadOverlayInfo(&info, target, id) || !FS_UnloadOverlayImage(&info)) {
        return 0;
    }
    return 1;
}
