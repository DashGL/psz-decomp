// FUN_020e21ec - readable. matched: src/arm9/FUN_020e21ec.c
/* Poll ongoing DWC NAS authentication, dispatching to GP login on success or retrying within the 10-second timeout. */
#include "psz_arm9_final_d.h"

void FdDwcLogin_PollAuth(void)
{
    FdDwcAuthResultBuf ok_res, err_res;
    FdDwcAuthParamBuf retry_param;

    if (FdDwcAuth_GetState() == 0x15) {
        FdDwcAuth_GetError(&ok_res.err_code);
        FdCrt_StrCpy(FdDwcLogin_GlobalDat.cnt->auth_token, ok_res.auth_token);
        FdCrt_StrCpy(FdDwcLogin_GlobalDat.cnt->partner_challenge, ok_res.partner_challenge);
        FdDwcAuth_Cleanup();
        FdDwcMem_Free(0, FdDwcLogin_GlobalDat.cnt->http_ctx, 0);
        FdDwcLogin_GlobalDat.cnt->http_ctx = 0;
        if (FdDwcAcc_IsAuthentic(FdDwcLogin_GlobalDat.cnt->user_data))
            FdDwcLogin_GlobalDat.auth_cb(FdDwcLogin_GlobalDat.cnt->auth_token, FdDwcLogin_GlobalDat.cnt->partner_challenge, FdDwcLogin_GlobalDat.cb_param);
        else
            FdDwcLogin_ConnectGp(FdDwcLogin_GlobalDat.cnt->auth_token, FdDwcLogin_GlobalDat.cnt->partner_challenge, FD_FN_PTR(FdDwcLogin_OnGpConnect), 3);
    } else if (FdDwcAuth_GetState()) {
        if (FD_TICKS_TO_MS(FdOs_GetTick(), FdDwcLogin_GlobalDat.cnt->start_tick) > 10000ULL) {
            FdDwcAuth_GetError(&err_res.err_code);
            FdDwcAuth_Cleanup();
            FdDwcMem_Free(0, FdDwcLogin_GlobalDat.cnt->http_ctx, 0);
            FdDwcLogin_GlobalDat.cnt->http_ctx = 0;
            FdDwcLogin_SetError(2, err_res.err_code);
        } else {
            FdDwcAuth_Cleanup();
            MI_CpuFill8(&retry_param, 0, sizeof(FdDwcAuthParamBuf));
            MI_CpuCopy8(FdDwcLogin_GlobalDat.cnt->player_name, &retry_param, (FdDwcUtil_WcsLen(FdDwcLogin_GlobalDat.cnt->player_name) << 1) + 2);
            FdCrt_StrCpy(retry_param.login_pw, FdDwcLogin_GlobalDat.cnt->login_pw_str);
            retry_param.alloc_fn = FD_FN_PTR(FdDwcMem_Alloc);
            retry_param.free_fn = FD_FN_PTR(FdDwcMem_Free);
            FdDwcAuth_Start(&retry_param, FdDwcLogin_GlobalDat.cnt->http_ctx);
        }
    }
}
