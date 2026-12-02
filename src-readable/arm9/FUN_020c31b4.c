// FUN_020c31b4 - readable. matched: src/arm9/FUN_020c31b4.c
/* Finalize any enabled main/sub 2D drawing contexts and always finalize the shared drawing state. */
#include <psz_engine_ext.h>

void DrawCtx_FinalizeAll(void)
{
    if (g_DrawCtxFlags.main_enabled == DRAW_CTX_ENABLED)
        DrawCtx_End2D(g_DrawCtxMain);
    if (g_DrawCtxFlags.sub_enabled == DRAW_CTX_ENABLED)
        DrawCtx_End2D(g_DrawCtxSub);
    DrawCtx_EndShared(g_DrawCtxShared);
}
