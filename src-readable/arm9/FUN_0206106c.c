// FUN_0206106c - readable. matched: src/arm9/FUN_0206106c.c
/* Categorize child AIDs 1..15 by state and transmit the highest-priority Multiboot parent packet. */
#include "psz_nitro_arm_v5.h"

void MBi_CommParentSendData(void)
{
    u16 state_bitmaps[5];
    u16 aid;
    s32 send_res;
    MI_CpuFill16(0, state_bitmaps, sizeof(state_bitmaps));
    {
        MBParentWork *parent_work = g_MbParentWork;
        for (aid = 1; aid <= MB_MAX_CHILD; aid++) {
            switch (parent_work->child_state[aid - 1]) {
            case MB_COMM_PSTATE_INIT_COMPLETE:
                state_bitmaps[0] |= (1 << aid);
                break;
            case MB_COMM_PSTATE_DISCONNECTED:
                state_bitmaps[1] |= (1 << aid);
                break;
            case MB_COMM_PSTATE_CONNECTED:
                state_bitmaps[2] |= (1 << aid);
                break;
            case MB_COMM_PSTATE_REQ_COMPLETE:
                state_bitmaps[3] |= (1 << aid);
                break;
            case MB_COMM_PSTATE_BOOT_REQUEST:
                state_bitmaps[4] |= (1 << aid);
                break;
            }
        }
    }
    if (state_bitmaps[3])
        send_res = MBi_CommParentSendCmd(MB_SEND_CMD_REQ_COMPLETE, state_bitmaps[3]);
    else if (state_bitmaps[0])
        send_res = MBi_CommParentSendCmd(MB_SEND_CMD_INIT_COMPLETE, state_bitmaps[0]);
    else if (state_bitmaps[4])
        send_res = MBi_CommParentSendCmd(MB_SEND_CMD_BOOT_REQUEST, state_bitmaps[4]);
    else if (state_bitmaps[2])
        send_res = MBi_CommParentSendCmd(MB_SEND_CMD_CONNECTED, state_bitmaps[2]);
    else if (state_bitmaps[1])
        send_res = MBi_CommParentSendKick();
    else
        send_res = MBi_CommParentSendBlock();
    if (send_res == MB_SEND_RESULT_RETRY_ALL)
        MBi_CommParentSendCmd(MB_SEND_CMD_RESET_ALL, 0xffff);
}
