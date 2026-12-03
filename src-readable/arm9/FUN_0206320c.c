// FUN_0206320c - readable. matched: src/arm9/FUN_0206320c.c
/* Dispatch Wireless Manager indication callbacks and forward child disconnect events (0x15). */
#include "psz_nitro_arm_v3.h"

void MBi_OnWmIndCallback(MBWmCallbackMsg *msg)
{
    if (msg->errcode)
        return;
    switch (msg->state) {
    case 7:
    case 9:
        break;
    case 0x15:
        g_MbCommCommon->callback(MB_COMM_PSTATE_DISCONNECTED, msg);
        break;
    case 0x19:
    case 0x1a:
        break;
    }
}
