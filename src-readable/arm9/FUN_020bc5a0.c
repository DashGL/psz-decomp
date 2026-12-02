// FUN_020bc5a0 - readable. matched: src/arm9/FUN_020bc5a0.c
/* Free an archive's owned payload buffer via its custom heap or global array delete. */
#include <psz_engine_v4.h>

void NARC_FreeBuffer(NARCArchive *arc)
{
    if (arc->owns_buf) {
        void *payload = arc->data_buf;

        if (payload) {
            void *custom_heap = arc->heap;

            if (custom_heap)
                ExpHeapWrap_Free(custom_heap, payload);
            else
                psz_delete_array(payload);
            arc->data_buf = 0;
        }
    }
}
