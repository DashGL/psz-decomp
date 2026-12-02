// FUN_020c5074 - readable. matched: src/arm9/FUN_020c5074.c
/* Free any attached stream buffer and run the base StreamTaskNode destructor. */
#include <psz_engine_v3.h>

StreamTaskNode *StreamTask_Dtor(StreamTaskNode *node)
{
    node->vtbl = g_StreamTaskVtbl;
    if (node->stream_buf)
        psz_free_aligned(node->stream_buf);
    StreamTaskBase_Dtor(node);
    return node;
}
