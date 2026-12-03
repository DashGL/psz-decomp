// FUN_02023238 - readable. matched: src/arm9/FUN_02023238.c
/* Process an incoming CPS TCP segment's ACK/FIN/payload, updating socket state, receive buffer, and waiters. */
#include "psz_arm_tail_v1.h"

void CPSi_HandleTcpDataAck(const u8 *ip, const u8 *tcp, u32 len)
{
    u8 *socket = CPSi_FindTcpSocket(ip, tcp);
    u32 ack_num, seq_num, tcp_flags, free_space, all_fit, irq_state;

    if (!socket) {
        CPSi_SendTcpRst(ip, tcp, len, 0);
        return;
    }
    ack_num = AT1_CPS_BE32_U16(tcp, 8);
    tcp_flags = tcp[13];
    if (AT1_INT(ack_num - AT1_U32_AT(socket, 48)) > 0)
        AT1_U32_AT(socket, 48) = ack_num;
    seq_num = AT1_CPS_BE32_U16(tcp, 4);
    if (socket[8] == 4 && AT1_U32_AT(socket, 36) != seq_num) {
        CPSi_SendTcpAck(socket, 0);
        return;
    }
    AT1_U16_AT(socket, 44) = AT1_CPS_BE16_U(AT1_U16_AT(tcp, 14));
    switch (socket[8]) {
    case 0:
    case 2:
        CPSi_SendTcpRst(ip, tcp, len, 0);
        break;
    case 3:
        socket[8] = 4;
        if (AT1_U32_AT(socket, 4) == 1)
            AT1_CPS_TCP_WAKE(socket);
        if (!len)
            break;
    case 4:
        AT1_U32_AT(socket, 52)++;
        free_space = AT1_U32_AT(socket, 60) - AT1_U32_AT(socket, 68);
        if (len > free_space) {
            all_fit = 0;
            len = free_space;
        } else
            all_fit = 1;
        if (len) {
            irq_state = AT1_OS_DisableInterrupts();
            AT1_MI_CpuCopy8(tcp + (AT1_INT(tcp[12] & 240) / 4),
                            AT1_PTR(AT1_U32_AT(socket, 64) + AT1_U32_AT(socket, 68)), len);
            AT1_U32_AT(socket, 68) += len;
            AT1_U32_AT(socket, 36) += len;
            AT1_OS_RestoreInterrupts(irq_state);
            if (AT1_U32_AT(socket, 4) == 2)
                AT1_CPS_TCP_WAKE(socket);
        }
        if (all_fit && (tcp_flags & 1)) {
            socket[8] = 6;
            AT1_U32_AT(socket, 36)++;
            CPSi_SendTcpFinAck(socket, 0);
            if (!len && AT1_U32_AT(socket, 4) == 2)
                AT1_CPS_TCP_WAKE(socket);
        } else if (len)
            CPSi_SendTcpAck(socket, 0);
        break;
    case 7:
    case 8:
        if (tcp_flags & 1) {
            AT1_U32_AT(socket, 36) += len + 1;
            CPSi_SendTcpAck(socket, 0);
            socket[8] = 0;
            if (AT1_U32_AT(socket, 4) == 2)
                AT1_CPS_TCP_WAKE(socket);
        } else {
            if (len) {
                AT1_U32_AT(socket, 36) += len;
                CPSi_SendTcpAck(socket, 0);
            }
            socket[8] = 8;
        }
        break;
    case 6:
    case 9:
        socket[8] = 0;
        if (AT1_U32_AT(socket, 4) == 2)
            AT1_CPS_TCP_WAKE(socket);
        break;
    default:
        if (tcp_flags & 1)
            AT1_U32_AT(socket, 36)++;
        CPSi_SendTcpAck(socket, 0);
        break;
    }
    OS_RescheduleThreadDirect();
}
