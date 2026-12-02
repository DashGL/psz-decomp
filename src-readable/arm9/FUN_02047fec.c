// FUN_02047fec - readable. matched: src/arm9/FUN_02047fec.c
/* Copy a 36-byte 3x3 view matrix into the FX render state and clear its dirty flags. */
#include <psz_stage_ext.h>

void FxRender_SetViewMatrix(const void *view_mtx)
{
    MI_Copy36B(view_mtx, g_FxViewMtxBuf);
    g_FxRenderStateWords[31] &= ~FX_VIEW_DIRTY_MASK;
}
