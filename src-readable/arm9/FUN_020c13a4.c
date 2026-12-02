// FUN_020c13a4 - readable. matched: src/arm9/FUN_020c13a4.c
/* Destroy the ExpHeap wrapper, free its backing buffer, and delete the wrapper object. */
#include <psz_engine_v3.h>

ExpHeapWrapper *ExpHeapWrap_Delete(ExpHeapWrapper *wrap)
{
    wrap->vtbl = g_ExpHeapVtbl;
    NNS_FndDestroyExpHeap(wrap->heap_handle);
    psz_delete_array(wrap->raw_buf);
    psz_delete(wrap);
    return wrap;
}
