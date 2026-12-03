// FUN_020ddec8 - readable. matched: src/arm9/FUN_020ddec8.c
/* Parse a DWC NAS authentication HTTP response and commit, delete, or wipe the console's saved identity per return code. */
#include "psz_arm9_final_d.h"

int FdDwcAuth_ParseResponse(void)
{
    FdDwcAuthWork *work = FdDwcAuth_GlobalDat.work;
    FdDwcNamedAllocFn alloc_fn = work->alloc_fn;
    FdDwcNamedFreeFn free_fn = work->free_fn;

    if (FdDwcHttp_ParseResponse(work->http_ctx, 0) != 1) {
        FdDwcAuth_GlobalDat.work->return_code = 0x4e84;
        return 0xe;
    }
    if (FdDwcAuth_ValidateResult())
        return 0xe;
    {
        int code = FdDwcAuth_GlobalDat.work->return_code;
        if (code < 0x4e84) {
            if (code == 0x4e22) {
                void *buf = alloc_fn(FdDwcAuth_AllocTagDat, 0x71f);
                if (!buf) {
                    FdDwcAuth_GlobalDat.work->return_code = 0x4e84;
                    return 2;
                }
                if (FdDwcCfg_SaveIdentity(&FdDwcAuth_IdentityDat, FD_ALIGN32(buf)) != 1) {
                    free_fn(FdDwcAuth_FreeTagDat, buf, 0);
                    FdDwcAuth_GlobalDat.work->return_code = 0x4e84;
                    return 0xf;
                }
                free_fn(FdDwcAuth_FreeTagDat, buf, 0);
            }
            return 0x15;
        }
        switch (code) {
        case 0x4e88:
            FdDwcCfg_DeleteIdentity(&FdDwcAuth_IdentityDat);
            FdDwcAuth_GlobalDat.work->return_code = 0x4e88;
            return 0x10;
        case 0x4e8c: {
            void *buf = alloc_fn(FdDwcAuth_AllocTagDat, 0x700);
            if (!buf) {
                FdDwcAuth_GlobalDat.work->return_code = 0x4e8c;
                return 0x11;
            }
            FdDwcCfg_ClearProfile(FD_ALIGN32(buf));
            free_fn(FdDwcAuth_FreeTagDat, buf, 0);
            FdDwcAuth_GlobalDat.work->return_code = 0x4e8c;
            return 0x11;
        }
        default:
            return 0x12;
        }
    }
}
