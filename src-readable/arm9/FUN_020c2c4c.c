// FUN_020c2c4c - readable. matched: src/arm9/FUN_020c2c4c.c
/* Clear BG0 character and screen VRAM regions when the BG layer has finished loading. */
#include <psz_engine_v5.h>

void G2dBgLayer_ClearVramIfReady(G2dBgLayerOwnerVolatile *owner)
{
    if (G2dBgLayer_IsReady(owner->data)) {
        u32 char_bytes = ENG5_VOLATILE_READ_U32(owner->data->vram_char_size);

        ENG5_MI_CPU_FILL_FAST(0, G2_GetBG0CharPtr(), char_bytes);
        ENG5_MI_CPU_FILL_FAST(0, G2_GetBG0ScrPtr(), G2D_VRAM_SCREEN_BYTES);
    }
}
