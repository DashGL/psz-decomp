// FUN_02068948 - readable. matched: src/arm9/FUN_02068948.c
/* Drain incoming ARM7 PXI receive FIFO messages, dispatching registered tag callbacks or echoing error replies. */
#include "psz_arm_tail_v1.h"

void PXIi_HandlerRecvFifoNotEmpty(void)
{
    At1PxiFifoMessage msg;
    int status;
    int tag;

    while (1) {
        status = At1_PxiReadFromFifo(&msg.raw);
        if (status == -4)
            break;
        if (status == -3)
            continue;
        tag = msg.e.tag;
        if (tag) {
            if (g_PxiCallbackTable[tag])
                g_PxiCallbackTable[tag](tag, msg.e.data, msg.e.err);
            else if (!msg.e.err) {
                msg.e.err = 1;
                (void)At1_PxiSetToFifo(msg.raw);
            }
        }
    }
}
