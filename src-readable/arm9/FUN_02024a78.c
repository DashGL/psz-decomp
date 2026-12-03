// FUN_02024a78 - readable. matched: src/arm9/FUN_02024a78.c
/* Run the CPS background timer loop driving DHCP leases, ARP cache expiry, socket timeouts, and fragment GC. */
#define FA_SELF_02024A78
#include "psz_arm9_final_a.h"

void FaCps_MainTimerLoop(void)
{
    u32 lease_timer, arp_timer, first_discover, dhcp_phase, now_tick;
    int idx;
    FaCpsArpEntry *arp;
    FaOsThreadNode *thread;

    g_FaCpsState->stop_requested = 0;
    MI_CpuFill8(g_FaCpsState->dhcp_sock_ctx, 0, 100);
    FA_CPS_SOCK_CTX_IN_LEN(g_FaCpsRawState) = 384;
    FA_CPS_SOCK_CTX_IN_PTR(g_FaCpsRawState) = FA_U32(g_FaCpsState->dhcp_out_buf);
    FA_CPS_SOCK_CTX_OUT_LEN(g_FaCpsRawState) = 384;
    FA_CPS_SOCK_CTX_OUT_PTR(g_FaCpsRawState) = FA_U32(g_FaCpsState->dhcp_in_buf);
    FaCps_SocketOpen(g_FaCpsState->dhcp_sock_ctx);
    lease_timer = 1;
    arp_timer = 1;
    first_discover = 1;
    g_FaCpsState->dhcp_state = 1;
    dhcp_phase = 0;

    for (;;) {
        FaOs_SleepMs(1000);
        if (g_FaCpsState->stop_requested)
            break;
        now_tick = FA_U32(FaOs_GetTick() >> 16);
        if (g_FaCpsState->link_up()) {
            if (--lease_timer == 0) {
                if (g_FaCpsState->mode_flags & 1) {
                    if (!dhcp_phase) {
                        FaCps_DhcpApplyStatic();
                        dhcp_phase = 1;
                    }
                } else switch (dhcp_phase) {
                case 0:
                    if (first_discover) {
                        g_FaCpsState->dhcp_state = 2;
                        first_discover = 0;
                    }
                    if (!FaCps_DhcpDiscover() || !FaCps_DhcpRequest(&lease_timer, 0)) {
                        FaCps_DhcpApplyStatic();
                        dhcp_phase = 3;
                    } else
                        dhcp_phase = 1;
                    break;
                case 1:
                    if (!FaCps_DhcpRequest(&lease_timer, 1) && lease_timer < 60)
                        dhcp_phase = 2;
                    break;
                case 2:
                    if (FaCps_DhcpRequest(&lease_timer, 2))
                        dhcp_phase = 1;
                    else if (lease_timer < 60) {
                        FaCps_ClearIpConfig(3);
                        arp_timer = 1;
                        lease_timer = 1;
                        dhcp_phase = 0;
                    }
                    break;
                case 3:
                    break;
                }
            }
        } else {
            FaCps_ClearIpConfig(1);
            arp_timer = 1;
            lease_timer = 1;
            dhcp_phase = 0;
        }

        for (idx = 0, arp = g_FaCpsState->arp_cache; idx < 8; idx++, arp++) {
            if (arp->ip_addr && FA_SHORT(now_tick - arp->timestamp) > 957)
                arp->ip_addr = 0;
        }
        if (g_FaCpsState->gateway_ip && --arp_timer == 0) {
            FaCps_SendArpRequest(g_FaCpsState->gateway_ip);
            arp_timer = 105;
        }
        for (thread = g_FaOsThreadTable[2]; thread; thread = thread->next) {
            FaCpsSockState *sock = thread->sock;
            if (!sock || !sock->owner_thread)
                continue;
            if (sock->tcp_state == 3 && FA_INT(now_tick - sock->last_tick) > 39) {
                sock->tcp_state = 1;
                sock->cur_window = sock->saved_window;
                sock->cur_seq = sock->saved_seq;
                continue;
            }
            if (sock->tcp_state == 2 && FA_INT(now_tick - sock->last_tick) > 39) {
                if (sock->wait_state == 1) {
                    sock->tcp_state = 0;
                    sock->wait_state = 0;
                    FaOs_WakeupThreadDirect(sock->owner_thread);
                }
                continue;
            }
            if (sock->tcp_state != 4 && sock->wait_state == 2) {
                sock->wait_state = 0;
                FaOs_WakeupThreadDirect(sock->owner_thread);
            }
        }
        {
            FaCpsFragSlot *frag = g_FaCpsState->frag_table;
            for (idx = 0; idx < 8; idx++, frag++) {
                if (frag->active_flag && FA_INT(now_tick - frag->timestamp) > 239) {
                    g_FaCpsState->free_fn(frag->buf_ptr);
                    frag->active_flag = 0;
                }
            }
        }
        FaCps_NotifyLinkTick(now_tick);
        if (g_FaCpsState->tick_hook)
            g_FaCpsState->tick_hook();
    }
    if (!(g_FaCpsState->mode_flags & 1) && dhcp_phase != 3)
        FaCps_DhcpRelease();
    FaCps_SocketClose();
}
