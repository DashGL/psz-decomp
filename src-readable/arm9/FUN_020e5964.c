// FUN_020e5964 - readable. matched: src/arm9/FUN_020e5964.c
/* Register host with ServerBrowser if client, then begin NAT negotiation with retries. */
#include "psz_upper_v6.h"

s32 DwcMatch_StartNatNeg(DwcNatNegReq *nn_req)
{
    if (nn_req->is_host == 0) {
        DwcMatchCtrl *ctrl = Upper6_DwcMatch_GetCtrl();
        s32 ip_str = Upper6_Gt2_IpPortToString(nn_req->ip, 0, 0);
        if (DwcMatch_HandleSbError(Upper6_Sb_AddServer(ctrl->sb_handle, ip_str, nn_req->port, nn_req->cookie)))
            return 2;
    }
    {
        void *completed_cb = UPPER6_MATCH_CB_PTR(Upper6_DwcMatch_NatNegCompleted);
        void *progress_cb = UPPER6_MATCH_CB_PTR(Upper6_DwcMatch_NatNegProgress);
        s32 attempt = 0;
        s32 nn_status;
        do {
            nn_status = Upper6_NatNeg_Begin(
                Upper6_Gt2_GetSocketHandle(*Upper6_DwcMatch_GetCtrl()->gt2_socket_ptr),
                nn_req->cookie,
                nn_req->is_host,
                progress_cb,
                completed_cb,
                nn_req);
            if (nn_status == 0 || nn_status != DWC_MATCH_NN_ERR_RETRY)
                break;
            attempt++;
        } while (attempt < DWC_MATCH_NN_RETRY_LIMIT);
        return nn_status;
    }
}
