// FUN_020247bc - readable. matched: src/arm9/FUN_020247bc.c
/* Dispatch a two-part write on the current thread's CPS socket by UDP, ICMP, SSL, or TCP mode. */
#include "psz_nns_arm_v4.h"

s32 CPSi_SocWriteTwoPart(const void *first_buf, s32 first_len, const void *second_buf, s32 second_len)
{
    CpsSoc4 *cur_soc = g_OsThreadInfo4.current->cps_soc;
    s32 sent_len;

    if (cur_soc) {
        if (cur_soc->state == CPS_UDP_STATE_OPEN_V4) {
            if (first_len)
                CPSi_SendUdpDatagram(first_buf, first_len, cur_soc);
            if (second_len)
                CPSi_SendUdpDatagram(second_buf, second_len, cur_soc);
            sent_len = first_len + second_len;
        } else if (cur_soc->state == CPS_UDP_STATE_PING_V4) {
            if (first_len)
                CPSi_SendIcmpEcho4(first_buf, first_len, cur_soc);
            if (second_len)
                CPSi_SendIcmpEcho4(second_buf, second_len, cur_soc);
            sent_len = first_len + second_len;
        } else if (cur_soc->is_ssl)
            sent_len = CPSi_SslWriteTwoPart(first_buf, first_len, second_buf, second_len, cur_soc);
        else
            sent_len = CPSi_TcpSendRaw(first_buf, first_len, second_buf, second_len, cur_soc);
        if (!g_CpsState4.tx_error_flag)
            return sent_len;
    }
    return 0;
}
