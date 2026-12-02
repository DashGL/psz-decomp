// FUN_02085e0c - readable. matched: src/arm9/FUN_02085e0c.c
/* Copy a PartySlotSnapshot's header word and two 16-byte vector blocks to the destination. */
#include <psz_gameplay_v3.h>

PartySlotSnapshot *PartySlotSnapshot_Copy(PartySlotSnapshot *dst, PartySlotSnapshot *src)
{
    dst->header = src->header;
    dst->block_a = src->block_a;
    dst->block_b = src->block_b;
    return dst;
}
