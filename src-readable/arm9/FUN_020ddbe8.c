// FUN_020ddbe8 - readable. matched: src/arm9/FUN_020ddbe8.c
/* Copy the 452-byte DWC auth result, normalizing out-of-range codes and negating errors >= 20100. */
#include "psz_upper_v8.h"

u32 DwcAuth_GetResult(DwcAuthResult *out_res)
{
    s32 code;
    u32 ret_code;
    if (!g_DwcAuthGlobals.ctx)
        Upper8_MiCpuFill8(out_res, 0, DWC_AUTH_RESULT_BYTES);
    Upper8_MiCpuCopy8(&g_DwcAuthGlobals.ctx->result, out_res, DWC_AUTH_RESULT_BYTES);
    code = out_res->status_code;
    if (code < DWC_AUTH_STATUS_MIN || code >= DWC_AUTH_STATUS_MAX)
        out_res->status_code = DWC_AUTH_STATUS_FALLBACK;
    code = out_res->status_code;
    ret_code = DWC_AUTH_STATUS_ERR_THRESHOLD;
    if (code >= DWC_AUTH_STATUS_ERR_THRESHOLD) {
        ret_code = 0u - UPPER8_TO_U32(code);
        out_res->status_code = ret_code;
    }
    return ret_code;
}
