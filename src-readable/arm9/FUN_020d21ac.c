// FUN_020d21ac - readable. matched: src/arm9/FUN_020d21ac.c
/* Check whether a GPI socket descriptor has pending data ready to receive. */
#include "psz_upper_v1.h"

u32 Gpi_CanReceiveOnSocket(u32 descriptor)
{
    return GsSocket_CanReceive(descriptor);
}
