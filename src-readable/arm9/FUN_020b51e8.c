// FUN_020b51e8 - readable. matched: src/arm9/FUN_020b51e8.c
/* Copy an 8-byte packet header (two signed tags, code halfword, and payload word). */
#include <psz_engine_v2.h>

void PacketHdr_Copy8(PacketHdr8 *dst, const PacketHdr8 *src)
{
    dst->tag0 = src->tag0;
    dst->tag1 = src->tag1;
    dst->code = src->code;
    dst->payload = src->payload;
}
