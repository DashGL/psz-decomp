// FUN_0205191c - readable. matched: src/arm9/FUN_0205191c.c
/* Copy a 12-byte EnemyWaveRawRec (8-byte header plus 4-byte tail) and return dst. */
#include <psz_combat.h>

EnemyWaveRawRec *EnemyWaveRec_Copy(EnemyWaveRawRec *dst_rec, const EnemyWaveRawRec *src_rec)
{
    dst_rec->head = src_rec->head;
    dst_rec->tail = src_rec->tail;
    return dst_rec;
}
