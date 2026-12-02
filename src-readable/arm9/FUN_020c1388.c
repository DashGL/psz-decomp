// FUN_020c1388 - readable. matched: src/arm9/FUN_020c1388.c
/* Destroy the underlying NNS_Fnd ExpHeap and free its backing buffer. */
#include <psz_engine_v3.h>

ExpHeapWrapper *ExpHeapWrap_Dtor(ExpHeapWrapper *wrap)
{
    wrap->vtbl = g_ExpHeapVtbl;
    NNS_FndDestroyExpHeap(wrap->heap_handle);
    psz_delete_array(wrap->raw_buf);
    return wrap;
}
