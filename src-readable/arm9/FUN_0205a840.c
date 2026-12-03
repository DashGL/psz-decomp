// FUN_0205a840 - readable. matched: src/arm9/FUN_0205a840.c
/* Authenticate (if cloneboot), decompress, cache-flush, and run static constructors for an overlay. */
#include "psz_nitro_arm_v5.h"

void FS_StartOverlay(FSOverlayInfo *ov)
{
    FSOverlayInfoFull *ov_full = N5_OV_INFO(ov);
    s32 img_size = FSi_GetOverlayBinarySize(ov);
    if (N5_HW_BOOT_TYPE == FS_OVERLAY_BOOT_CLONEBOOT) {
        s32 digest_ok = 0;
        if ((ov_full->compressed_and_flag >> 24) & FS_OVERLAY_FLAG_AUTHENTICATED) {
            if (ov_full->id < N5_FS_DIGEST_COUNT)
                digest_ok = FSi_CompareOverlayDigest(N5_CONST_BYTE_PTR(&g_FsOverlayDigestTable[ov_full->id]),
                                                     N5_CONST_PTR(ov_full->ram_address), img_size);
        }
        if (!digest_ok) {
            MI_CpuFill8(N5_PTR(ov_full->ram_address), 0, img_size);
            OS_Terminate();
            return;
        }
    }
    if ((ov_full->compressed_and_flag >> 24) & FS_OVERLAY_FLAG_COMPRESSED)
        MIi_UncompressBackward(ov_full->ram_address + img_size);
    DC_FlushRange(N5_CONST_PTR(ov_full->ram_address), ov_full->ram_size);
    {
        FSStaticInitFn *ctor_cur = ov_full->sinit_init;
        FSStaticInitFn *ctor_end = ov_full->sinit_init_end;
        for (; ctor_cur < ctor_end; ctor_cur++) {
            if (*ctor_cur)
                (*ctor_cur)();
        }
    }
}
