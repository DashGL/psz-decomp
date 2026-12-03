// FUN_020dabc4 - readable. matched: src/arm9/FUN_020dabc4.c
/* Release all allocated DWC AC sub-buffers tracked in alloc_mask in reverse allocation order. */
#include "psz_upper_v8.h"

void DwcAc_FreeSubBuffers(void)
{
    DwcAcWork *work = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_WORK);
    if (!work)
        return;
    if (work->alloc_mask & DWC_AC_SUBBUF_SCAN) {
        void *buf = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_SCAN);
        work->alloc_mask &= ~DWC_AC_SUBBUF_SCAN;
        work->free_fn(DWC_AC_SUBBUF_SCAN, buf, DWC_AC_SCAN_SIZE);
    }
    if (work->alloc_mask & DWC_AC_SUBBUF_SLOT2) {
        void *buf = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_SLOT2);
        work->alloc_mask &= ~DWC_AC_SUBBUF_SLOT2;
        work->free_fn(DWC_AC_SUBBUF_SLOT2, buf, DWC_AC_SLOT2_SIZE);
    }
    if (work->alloc_mask & DWC_AC_SUBBUF_WCM) {
        void *buf = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_WCM);
        work->alloc_mask &= ~DWC_AC_SUBBUF_WCM;
        work->free_fn(DWC_AC_SUBBUF_WCM, buf, DWC_AC_WCM_SIZE);
    }
    if (work->alloc_mask & DWC_AC_SUBBUF_SLOT0) {
        void *buf = DwcAc_GetSubBuffer(DWC_AC_SUBBUF_SLOT0);
        work->alloc_mask &= ~DWC_AC_SUBBUF_SLOT0;
        work->free_fn(DWC_AC_SUBBUF_SLOT0, buf, DWC_AC_SLOT0_SIZE);
    }
    if (work->alloc_mask & DWC_AC_SUBBUF_WORK) {
        work->alloc_mask &= ~DWC_AC_SUBBUF_WORK;
        work->free_fn(DWC_AC_SUBBUF_WORK, work, DWC_AC_WORK_SIZE);
        g_DwcAcSubBuffers[3] = 0;
    }
}
