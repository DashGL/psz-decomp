// FUN_02052f70 - readable. matched: src/arm9/FUN_02052f70.c
/* Return the pointer to the active ARM9 Wireless Manager work buffer. */
#include "psz_nitro_arm_v3.h"

WMArm9Buf *WM_GetSystemWork(void)
{
    return g_WmBufPtrs[1];
}
