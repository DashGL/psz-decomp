// FUN_0202447c - readable. matched: src/arm9/FUN_0202447c.c
/* Consume byte_count bytes from the current thread's SSL or plain TCP receive buffer. */
#include "psz_nns_arm_v3.h"

void CPS_SocConsume(u32 byte_count)
{
    CpsSoc *soc = g_OsThreadInfoD.current->cps_soc;

    if (!soc)
        return;
    if (soc->is_ssl) {
        CPSi_SslConsume(byte_count, soc);
        return;
    }
    CPSi_TcpConsume(byte_count, soc);
}
