// FUN_020e04b8 - readable. matched: src/arm9/FUN_020e04b8.c
/* Return the current DWC error code along with its detail code and error category. */
#include "psz_upper_v6.h"

u32 DwcError_GetDetailAndCategory(u32 *out_detail, u32 *out_category)
{
    if (out_detail)
        *out_detail = g_DwcErrorState.err_code;
    if (out_category) {
        switch (g_DwcErrorState.err_type) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 8:
            *out_category = DWC_ERR_CAT_COMMON;
            break;
        case 6:
            *out_category = DWC_ERR_CAT_NETWORK;
            break;
        case 7:
            *out_category = DWC_ERR_CAT_FATAL_NET;
            break;
        case 10:
        case 11:
        case 12:
        case 13:
            *out_category = DWC_ERR_CAT_DISCONNECT;
            break;
        case 1:
        case 9:
            *out_category = DWC_ERR_CAT_FATAL;
            break;
        case 14:
            *out_category = DWC_ERR_CAT_ND;
            break;
        case 15:
        case 17:
        case 19:
            *out_category = DWC_ERR_CAT_COMMON;
            break;
        case 16:
        case 18:
        case 20:
            *out_category = DWC_ERR_CAT_RETRY;
            break;
        default:
            *out_category = DWC_ERR_CAT_NONE;
            break;
        }
    }
    return g_DwcErrorState.err_type;
}
