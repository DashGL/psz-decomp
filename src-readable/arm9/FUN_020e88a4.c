// FUN_020e88a4 - readable. matched: src/arm9/FUN_020e88a4.c
/* Map a GP result code during matchmaking to a DWC matchmaking error. */
#include "psz_upper_v6.h"

u32 DwcMatch_HandleGpResult(u32 gp_result, u32 err_detail)
{
    u32 err_type = gp_result;
    if (!err_type)
        return 0;
    switch (gp_result) {
    case 1:
        err_type = DWC_ERROR_FATAL;
        err_detail = DWC_GP_DETAIL_NEG1;
        break;
    case 2:
        err_type = DWC_ERROR_FATAL;
        err_detail = DWC_GP_DETAIL_NEG2;
        break;
    case 3:
        err_type = DWC_ERROR_NETWORK;
        err_detail = DWC_GP_DETAIL_NEG10;
        break;
    case 4:
        err_type = DWC_ERROR_NETWORK;
        err_detail = DWC_GP_DETAIL_NEG20;
        break;
    }
    DwcMatch_HandleError(err_type, err_detail - DWC_ECODE_MATCH_GP_BASE);
    return gp_result;
}
