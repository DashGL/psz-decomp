// FUN_02025a2c - readable. matched: src/arm9/FUN_02025a2c.c
/* Send a DNS A-record query over UDP port 53 to dns_server_ip. */
#include "psz_nns_arm_v3.h"

s32 CPSi_DnsQueryServer(s32 host_name, u32 dns_server_ip, s32 out_buf)
{
    s32 status;

    if (!dns_server_ip)
        return -1;
    CPS_SocReset();
    CPS_SocUse();
    CPS_SocBind(0, CPS_DNS_PORT, dns_server_ip);
    status = CPSi_DnsExchange(host_name, CPS_DNS_TYPE_A, out_buf, 0, 0);
    CPS_SocRelease();
    return status;
}
