// FUN_020e234c - readable. matched: src/arm9/FUN_020e234c.c
/* Handle GP GetInfo during new-profile authentication: claim an unused profile's lastname or confirm ownership and commit. */
#include "psz_arm9_final_d.h"

void FdDwcLogin_OnGpGetInfo(void *gp_conn, FdDwcGpInfoMsg *info)
{
    char key_buf_a[24], key_buf_b[20], key_buf_c[20];

    if (info->result == 0) {
        FdDwcLoginCnt *cnt = FD_VOL_LOAD_PTR(FdDwcLogin_GlobalDat.cnt);
        int state = cnt->state;
        if (state == 3) {
            if (info->lastname[0] == 0) {
                FdDwcAcc_FormatLoginStr(cnt->user_data->pseudo_id, cnt->product_id, key_buf_a + 2);
                if (!FdDwcLogin_HandleGpResult(FdGp_SetInfo(gp_conn, 0x705, key_buf_a + 2))) {
                    FD_AS_PTR_AS(FdDwcLoginCnt, FD_VOL_LOAD_PTR(FdDwcLogin_GlobalDat.cnt))->state = 4;
                    if (FdDwcLogin_HandleGpResult(FdGp_GetInfo(gp_conn, info->profile_id, 0, 0, FD_FN_PTR(FdDwcLogin_OnGpGetInfo), 0)))
                        return;
                }
            } else {
                FdGp_DisconnectForRetry(gp_conn);
                FdDwcLogin_StartAuth(FD_FN_PTR(FdDwcLogin_OnAuthRetryDone), 0);
                FD_AS_PTR_AS(FdDwcLoginCnt, FD_VOL_LOAD_PTR(FdDwcLogin_GlobalDat.cnt))->state = 1;
            }
        } else if (state == 4) {
            FdDwcAcc_FormatLoginStr(cnt->user_data->pseudo_id, cnt->product_id, key_buf_b + 1);
            if (!FdCrt_StrCmp(info->lastname, key_buf_b + 1)) {
                FdDwcLoginCnt *cur = FD_VOL_LOAD_PTR(FdDwcLogin_GlobalDat.cnt);
                FdDwcAcc_FormatLoginStr(&cur->temp_id, cur->product_id, key_buf_c);
                cur = FD_VOL_LOAD_PTR(FdDwcLogin_GlobalDat.cnt);
                FdDwcAcc_CommitAuthId(cur->user_data, &cur->temp_id, info->profile_id);
                FD_AS_PTR_AS(FdDwcLoginCnt, FD_VOL_LOAD_PTR(FdDwcLogin_GlobalDat.cnt))->state = 2;
                FdDwcLogin_OnGpConnect(gp_conn, &FD_AS_PTR_AS(FdDwcLoginCnt, FD_VOL_LOAD_PTR(FdDwcLogin_GlobalDat.cnt))->last_msg, 0);
            } else {
                if (FdDwcLogin_HandleGpResult(FdGp_GetInfo(gp_conn, info->profile_id, 0, 0, FD_FN_PTR(FdDwcLogin_OnGpGetInfo), 0)))
                    return;
            }
        }
    }
}
