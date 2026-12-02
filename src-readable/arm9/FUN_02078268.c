// FUN_02078268 - readable. matched: src/arm9/FUN_02078268.c
/* Copy the 22-byte header, word payload, and trailing halfword of a quest result record. */
#include <psz_gameplay_v4.h>

QuestResultRecord *QuestResultRecord_Copy(QuestResultRecord *dst, QuestResultRecord *src)
{
    dst->head = src->head;
    dst->body = src->body;
    dst->tail = src->tail;
    return dst;
}
