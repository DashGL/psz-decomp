// FUN_020628c0 - readable. matched: src/arm9/FUN_020628c0.c
/* Return TRUE if Multiboot parent comm state is idle and ready to accept a new child connection. */
#include "psz_nitro_arm_v3.h"

s32 MBi_CanAcceptChild(void)
{
    s32 can_accept = 0;
    s32 state_clear = 0;
    s32 parent_idle = 0;
    MBCommCommon *comm = g_MbCommCommon;

    if (comm->conn_flag_b == 1 && !comm->is_parent_flag)
        parent_idle = 1;
    if (parent_idle) {
        if (!comm->conn_flag_a)
            state_clear = 1;
    }
    if (state_clear && comm->conn_flag_c)
        can_accept = 1;
    return can_accept;
}
