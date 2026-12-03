// FUN_02055578 - readable. matched: src/arm9/FUN_02055578.c
/* Start Wireless Manager key sharing as double-buffered 2-byte data sharing across all AIDs. */
#include "psz_nitro_arm_v4.h"

u32 WM_StartKeySharing(u32 ds_info, u32 port)
{
    return WM_StartDataSharing(ds_info, port, WM_KEYSHARING_AID_MASK,
        WM_KEYSHARING_DATA_LEN, WM_KEYSHARING_DOUBLE_MODE);
}
