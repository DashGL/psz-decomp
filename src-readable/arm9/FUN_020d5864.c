// FUN_020d5864 - readable. matched: src/arm9/FUN_020d5864.c
/* Return non-zero if a packet begins with the 6-byte GameSpy NATNeg magic signature. */
#include "psz_upper_v3.h"

s32 NatNeg_IsMagicPacket(const void *packet)
{
    return Upper_MemCmp(packet, g_NatNegMagicBytes, NATNEG_MAGIC_LEN) == 0;
}
