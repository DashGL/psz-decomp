// FUN_020d7a44 - readable. matched: src/arm9/FUN_020d7a44.c
/* Reset a 3-word ServerBrowsing query queue header (tail, head, count) to zero. */
#include "psz_upper_v1.h"

void SbQueryQueue_Reset(SbQueryQueue *queue)
{
    queue->tail = 0;
    queue->head = 0;
    queue->count = 0;
}
