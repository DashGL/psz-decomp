// FUN_020d554c - readable. matched: src/arm9/FUN_020d554c.c
/* Classify NAT type, promiscuity, and port-mapping scheme from collected Natify probe mappings and restriction flags. */
#include "psz_arm9_final_d.h"

int FdNatify_DetermineType(FdNatInfo *nat)
{
    int ip_restr, port_restr;

    nat->nat_type = 6;
    nat->promiscuity = 4;
    nat->qr2_compatible = 1;
    if (!nat->mappings[0].pub_ip || !nat->mappings[1].pub_ip || !nat->mappings[2].pub_ip)
        return 0;
    port_restr = nat->port_restricted;
    if (!port_restr && !nat->ip_restricted && nat->mappings[0].pub_ip == nat->mappings[0].priv_ip)
        nat->nat_type = 0;
    else if (nat->mappings[0].pub_ip == nat->mappings[0].priv_ip)
        nat->nat_type = 1;
    else {
        ip_restr = nat->ip_restricted;
        if (!ip_restr && !port_restr && FdCrt_Abs(FD_AS_INT(nat->mappings[2].pub_port) - FD_AS_INT(nat->mappings[1].pub_port)) >= 1) {
            nat->nat_type = 5;
            nat->promiscuity = 0;
        } else if (ip_restr && !port_restr && FdCrt_Abs(FD_AS_INT(nat->mappings[2].pub_port) - FD_AS_INT(nat->mappings[1].pub_port)) >= 1) {
            nat->nat_type = 5;
            nat->promiscuity = 2;
        } else if (!ip_restr && port_restr && FdCrt_Abs(FD_AS_INT(nat->mappings[2].pub_port) - FD_AS_INT(nat->mappings[1].pub_port)) >= 1) {
            nat->nat_type = 5;
            nat->promiscuity = 3;
        } else if (ip_restr && port_restr && FdCrt_Abs(FD_AS_INT(nat->mappings[2].pub_port) - FD_AS_INT(nat->mappings[1].pub_port)) >= 1) {
            nat->nat_type = 5;
            nat->promiscuity = 1;
        } else if (port_restr)
            nat->nat_type = 4;
        else if (ip_restr && !port_restr)
            nat->nat_type = 3;
        else if (!ip_restr && !port_restr)
            nat->nat_type = 2;
        else
            nat->nat_type = 6;
    }
    if (nat->mappings[0].pub_port == nat->mappings[0].priv_port &&
        nat->mappings[1].pub_port == nat->mappings[1].priv_port &&
        nat->mappings[2].pub_port == nat->mappings[2].priv_port)
        nat->mapping_scheme = 1;
    else if (nat->mappings[0].pub_port == nat->mappings[1].pub_port &&
             nat->mappings[1].pub_port == nat->mappings[2].pub_port)
        nat->mapping_scheme = 2;
    else if (nat->mappings[0].pub_port == nat->mappings[0].priv_port &&
             FD_AS_INT(nat->mappings[2].pub_port) - FD_AS_INT(nat->mappings[1].pub_port) == 1)
        nat->mapping_scheme = 4;
    else if (FD_AS_INT(nat->mappings[2].pub_port) - FD_AS_INT(nat->mappings[1].pub_port) == 1)
        nat->mapping_scheme = 3;
    else
        nat->mapping_scheme = 0;
    if (nat->mappings[3].pub_port && nat->mappings[0].pub_port != nat->mappings[3].pub_port)
        nat->qr2_compatible = 0;
    return 1;
}
