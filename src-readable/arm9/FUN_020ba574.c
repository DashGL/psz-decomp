// FUN_020ba574 - readable. matched: src/arm9/FUN_020ba574.c
/* Copy a 72-byte FSFile descriptor using grouped word/struct transfers. */
#include <psz_engine_v4.h>

FSFileCopyLayout *FSFile_CopyDescriptor(FSFileCopyLayout *dst, const FSFileCopyLayout *src)
{
    dst->head_pair = src->head_pair;
    dst->field08 = src->field08;
    dst->field0c = src->field0c;
    dst->field10 = src->field10;
    dst->field14 = src->field14;
    dst->mid_pair = src->mid_pair;
    dst->quad_block = src->quad_block;
    dst->tail_block = src->tail_block;
    return dst;
}
