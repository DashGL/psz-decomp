// FUN_02080e34 - readable. matched: src/arm9/FUN_02080e34.c
/* Validate player/category bounds and write a received canvas bitmap into storage. */
#include <psz_status.h>

int CanvasNet_StoreBitmap(int player_idx, int category_idx, void *pixels)
{
    if (player_idx < 0 || player_idx >= CANVAS_PLAYER_MAX)
        return 0;
    if (category_idx < 0 || category_idx >= CANVAS_CATEGORY_MAX)
        return 0;
    if (NetSession_HasFlag(1) && g_CanvasNetStoreFlag)
        CanvasStore_WriteEntry(CanvasStore_GetInstance(), player_idx, pixels,
                               category_idx);
    return 1;
}
