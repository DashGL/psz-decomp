// FUN_020d86d0 - readable. matched: src/arm9/FUN_020d86d0.c
/* Set the private IPv4 address and query port on a ServerBrowsing server entry. */
#include "psz_upper_v1.h"

void SbServer_SetPrivateEndpoint(SbServer *server, u32 ip_addr, u32 port)
{
    server->private_ip = ip_addr;
    server->private_port = port;
}
