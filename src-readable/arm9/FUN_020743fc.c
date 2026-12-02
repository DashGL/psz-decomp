// FUN_020743fc - readable. matched: src/arm9/FUN_020743fc.c
/* Copy a 16-byte network packet header (2 opcode bytes + 7 halfword payload fields). */
#include <psz_gameplay_v4.h>

NetPacketHeader16 *NetPacketHeader16_Copy(NetPacketHeader16 *dst, const NetPacketHeader16 *src)
{
    dst->opcode = src->opcode;
    dst->subcode = src->subcode;
    dst->payload = src->payload;
    return dst;
}
