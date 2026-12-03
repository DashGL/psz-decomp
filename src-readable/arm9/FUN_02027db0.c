// FUN_02027db0 - readable. matched: src/arm9/FUN_02027db0.c
/* Query SOCL socket readiness and error status bits for poll/status checks. */
#include "psz_nns_arm_v4.h"

s32 SOCL_GetStatus(SoclSocket4 *sock)
{
    s32 status_bits = 0;

    if (SOCL_SocketIsInvalid4(sock))
        status_bits |= SOCL_STATUS_INVALID;
    else {
        if (NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_ERROR)
            status_bits |= SOCL_STATUS_ERROR;
        if (sock->flag_mode == SOCL_MODE_UDP || (NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_CONNECTED)) {
            OSIntrMode irq_state = OS_DisableInterrupts();

            if (SOCL_GetRecvBufferLength4(sock) > 0)
                status_bits |= SOCL_STATUS_READABLE;
            if (SOCLi_GetSendBufferFreeSpace4(sock) > 0)
                status_bits |= SOCL_STATUS_WRITABLE;
            OS_RestoreInterrupts(irq_state);
        }
        if (nns4_socl_is_stream(sock)) {
            if ((NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_CONNECTED) && sock->cps_state != CPS_TCP_STATE_ESTABLISHED_V4) {
                if (!(status_bits & SOCL_STATUS_READABLE))
                    NNS4_VOLATILE_S16(sock->state_flags) &= ~SOCL_FLAG_CONN_MASK;
            }
            if (!(NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_CONNECTING) && !(NNS4_VOLATILE_S16(sock->state_flags) & SOCL_FLAG_CONNECTED))
                status_bits |= SOCL_STATUS_HUP;
        }
    }
    return status_bits;
}
