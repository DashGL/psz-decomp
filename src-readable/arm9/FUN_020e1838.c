// FUN_020e1838 - readable. matched: src/arm9/FUN_020e1838.c
/* Map a GT2 result status during login/setup to a DWC login error code. */
#include "psz_upper_v6.h"

u32 DwcMain_HandleGt2Error(u32 gt2_status, u32 err_detail)
{
    u32 ret_status = gt2_status;
    u32 err_type = gt2_status;
    if (!gt2_status)
        return 0;
    switch (gt2_status) {
    case 1:
        err_type = DWC_ERROR_FATAL;
        err_detail = ~0u;
        break;
    case 2:
    case 5:
        err_type = DWC_ERROR_NONE;
        err_detail = 0;
        ret_status = 0;
        break;
    case 3:
        err_type = DWC_ERROR_NETWORK;
        err_detail = DWC_GP_DETAIL_NEG10;
        break;
    case 4:
        err_type = DWC_ERROR_NETWORK;
        err_detail = DWC_GP_DETAIL_NEG30;
        break;
    case 6:
        err_type = DWC_ERROR_NETWORK;
        err_detail = DWC_GP_DETAIL_NEG70;
        break;
    case 7:
        err_type = DWC_ERROR_NETWORK;
        err_detail = DWC_GP_DETAIL_NEG80;
        break;
    }
    if (err_type)
        Upper6_DwcLogin_HandleError(err_type, err_detail - DWC_ECODE_LOGIN_GT2_BASE);
    return ret_status;
}
