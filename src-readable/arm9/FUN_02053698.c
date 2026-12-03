// FUN_02053698 - readable. matched: src/arm9/FUN_02053698.c
/* Compute the double-buffered 32-byte-aligned Multi-Play receive buffer size for parent or child. */
#include "psz_nitro_arm_v5.h"

s32 WM_GetMPReceiveBufferSize(void)
{
    WMArm9Work *arm9_work = WM_GetSystemWork();
    s32 is_parent;
    u16 max_recv_size;
    if (WMi_CheckStateEx(2, WM_STATE_PARENT, WM_STATE_CHILD))
        return 0;
    DC_InvalidateRange(&arm9_work->status->mp_flag, 4);
    if (arm9_work->status->mp_flag == 1)
        return 0;
    DC_InvalidateRange(&arm9_work->status->mp_role_aid, 2);
    is_parent = N5_BOOL(arm9_work->status->mp_role_aid == 0);
    DC_InvalidateRange(&arm9_work->status->mp_max_recv_size, 2);
    max_recv_size = arm9_work->status->mp_max_recv_size;
    if (is_parent == 1) {
        DC_InvalidateRange(&arm9_work->status->mp_max_entry, 2);
        return (((max_recv_size + WM_MP_RECV_HDR_OVERHEAD) * arm9_work->status->mp_max_entry
                 + WM_MP_PARENT_RECV_PAD) & ~0x1fu) << 1;
    }
    return ((max_recv_size + WM_MP_CHILD_RECV_PAD) & ~0x1fu) << 1;
}
