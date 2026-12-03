// FUN_0205a4ac - readable. matched: src/arm9/FUN_0205a4ac.c
/* Return the ROM image size of an overlay, using compressed size when compression flag is set. */
#include "psz_nitro_arm_v3.h"

u32 FS_GetOverlayImageSize(const FSOverlayInfo *ov)
{
    const FSOverlayInfoImpl *impl = FS_OV_IMPL(ov);
    if (impl->flag & FS_OVERLAY_FLAG_COMPRESSED)
        return impl->compressed;
    return impl->ram_size;
}
