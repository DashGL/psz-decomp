// FUN_020e20c8 - readable. matched: src/arm9/FUN_020e20c8.c
/* Prepare DWC NAS authentication parameters from authentic or temporary login IDs and start the async auth request. */
#include "psz_arm9_final_d.h"

void FdDwcLogin_StartAuth(void *auth_cb, int cb_param)
{
    FdDwcAuthParamBuf auth_param;

    MI_CpuFill8(&auth_param, 0, sizeof(FdDwcAuthParamBuf));
    FdDwcLogin_GlobalDat.auth_cb = auth_cb;
    FdDwcLogin_GlobalDat.cb_param = cb_param;
    if (FdDwcAcc_IsAuthentic(FdDwcLogin_GlobalDat.cnt->user_data)) {
        FdDwcLoginCnt *cnt = FdDwcLogin_GlobalDat.cnt;
        FdDwcUserData *ud = cnt->user_data;
        FdDwcAcc_FormatLoginStr(ud->auth_id, ud->gamecode, cnt->login_id_str);
    } else {
        if (!FdDwcAcc_HasTempId(&FdDwcLogin_GlobalDat.cnt->temp_id)) {
            if (FdDwcAcc_HasPseudoId(FdDwcLogin_GlobalDat.cnt->user_data->pseudo_id)) {
                FdDwcLoginCnt *cnt = FdDwcLogin_GlobalDat.cnt;
                cnt->temp_id = *FD_AS_PTR_AS(FdDwcAuthVec12, cnt->user_data->pseudo_id);
            } else
                FdDwcAcc_InitTempId(&FdDwcLogin_GlobalDat.cnt->temp_id);
        } else {
            FdDwcAcc_GenerateLoginId(&FdDwcLogin_GlobalDat.cnt->temp_id,
                                     FD_AS_U32((FdOs_GetTick() * FD_LCG_MULT + FD_LCG_INC) >> 32));
        }
        {
            FdDwcLoginCnt *cnt = FdDwcLogin_GlobalDat.cnt;
            FdDwcAcc_FormatLoginStr(&cnt->temp_id, cnt->product_id, cnt->login_id_str);
        }
    }
    {
        int name_len = FdDwcUtil_WcsLen(FdDwcLogin_GlobalDat.cnt->player_name);
        MI_CpuCopy8(FdDwcLogin_GlobalDat.cnt->player_name, auth_param.player_name, name_len * 2 + 2);
        FdCrt_StrCpy(auth_param.login_pw, FdDwcLogin_GlobalDat.cnt->login_pw_str);
        auth_param.alloc_fn = FD_FN_PTR(FdDwcMem_Alloc);
        auth_param.free_fn = FD_FN_PTR(FdDwcMem_Free);
        {
            FdDwcHttpCtx *http = FdDwcMem_AllocAlign(0, 0x1c14, 4);
            FdDwcLogin_GlobalDat.cnt->http_ctx = http;
            FdDwcLogin_GlobalDat.cnt->start_tick = FdOs_GetTick();
            FdDwcAuth_Start(&auth_param, http);
        }
    }
}
