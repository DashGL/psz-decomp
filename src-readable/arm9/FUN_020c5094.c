// FUN_020c5094 - readable. matched: src/arm9/FUN_020c5094.c
/* Free any attached stream buffer, run the base destructor, and release the StreamTaskNode. */
#include <psz_engine_v3.h>

StreamTaskNode *StreamTask_Delete(StreamTaskNode *node)
{
    node->vtbl = g_StreamTaskVtbl;
    if (node->stream_buf)
        psz_free_aligned(node->stream_buf);
    StreamTaskBase_Dtor(node);
    psz_free_node(node);
    return node;
}
