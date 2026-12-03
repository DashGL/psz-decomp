// FUN_02027c18 - readable. matched: src/arm9/FUN_02027c18.c
/* Allocate a temporary CPS socket work buffer and resolve host_name to an IPv4 address. */
#include "psz_nns_arm_v3.h"

u32 SOCL_GetHostByName(const char *host_name)
{
    u8 *work_buf;
    CpsSoc temp_soc;
    u32 host_ip;

    if (!host_name)
        return 0;
    work_buf = g_SoclConfig->alloc_fn(SOCL_DNS_WORK_SIZE);
    if (!work_buf)
        return 0;
    MI_CpuFill8(&temp_soc, 0, sizeof(temp_soc));
    temp_soc.rcvbuf_data = work_buf;
    temp_soc.rcvbuf_size = SOCL_DNS_RCVBUF_SIZE;
    temp_soc.sndbuf_data = work_buf + SOCL_DNS_RCVBUF_SIZE;
    temp_soc.sndbuf_size = SOCL_DNS_SNDBUF_SIZE;
    CPS_SocRegister(&temp_soc);
    host_ip = CPS_Resolve(host_name);
    CPS_SocUnRegister();
    g_SoclConfig->free_fn(work_buf);
    return host_ip;
}
