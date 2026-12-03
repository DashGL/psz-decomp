// FUN_02020f6c - readable. matched: src/arm9/FUN_02020f6c.c
/* Clear active CPS IP configuration, wake waiting socket threads, release fragment buffers, and notify listeners. */
#define FA_SELF_02020F6C
#include "psz_arm9_final_a.h"

void FaCps_ClearIpConfig(int reason)
{
    int had_ip = FA_NEZ(CPSMyIp);
    int slot_idx;
    FaOsThreadNode *thread;
    FaCpsFragSlot *frag;

    CPSNoIpReason = reason;
    CPSMyIp = 0;
    CPSNetMask = 0;
    CPSGatewayIp = 0;
    CPSDnsIp0 = 0;
    CPSDnsIp1 = 0;
    CPSDhcpIp = 0;
    if (!had_ip)
        return;

    MI_CpuFill8(g_FaCpsArpTableRaw, 0, 0x60);
    for (thread = g_FaOsThreadTable[2]; thread; thread = thread->next) {
        FaCpsSockState *sock = thread->sock;
        if (sock && sock->owner_thread) {
            if (sock->tcp_state != 10 && sock->tcp_state != 11)
                sock->tcp_state = 0;
            if (sock->wait_state) {
                sock->wait_state = 0;
                FaOs_WakeupThreadDirect(sock->owner_thread);
            }
        }
    }
    for (slot_idx = 0, frag = g_FaCpsFragTable; slot_idx < 8; slot_idx++, frag++) {
        if (frag->active_flag) {
            CPSFree(frag->buf_ptr);
            frag->active_flag = 0;
        }
    }
    FaCps_OnIpLostNotify();
}
