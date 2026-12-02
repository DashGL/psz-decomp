// FUN_020aec44 - readable. matched: src/arm9/FUN_020aec44.c
/* Allocate tile VRAM from a UI label pool, configure the label component geometry, and hide it initially. */
#include <psz_ui_v5.h>

void UiLabelPool_AllocComponent(UiLabelPool *pool, void *label_ctrl, s32 pos_x, s32 pos_y, s32 width, s32 height)
{
    UiLabelDesc desc = g_UiLabelDescTemplate;
    s32 tiles_w, tiles_h;

    desc.vram_off = pool->vram_base + pool->vram_cursor;
    desc.width = width;
    desc.height = height;
    desc.pos_x = pos_x;
    desc.pos_y = pos_y;
    tiles_w = UiLabel_CalcTileSpan(label_ctrl, width, pos_x);
    tiles_h = UiLabel_CalcTileSpan(label_ctrl, height, pos_y);
    pool->vram_cursor += tiles_w * tiles_h;
    UiLabel_Configure(label_ctrl, &desc);
    UiLabel_SetVisible(label_ctrl, 0);
}
