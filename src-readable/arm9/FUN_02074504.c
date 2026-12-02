// FUN_02074504 - readable. matched: src/arm9/FUN_02074504.c
/* Copy a 20-byte ZoneCard record via a 9-halfword block assignment plus trailing halfword. */
#include <psz_gameplay_v2.h>

ZoneCardRecord20 *ZoneCard_CopyRecord20(ZoneCardRecord20 *dst_rec, const ZoneCardRecord20 *src_rec)
{
    dst_rec->head = src_rec->head;
    dst_rec->tail = src_rec->tail;
    return dst_rec;
}
