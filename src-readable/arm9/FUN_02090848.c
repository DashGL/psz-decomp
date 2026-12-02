// FUN_02090848 - readable. matched: src/arm9/FUN_02090848.c
/* Enable the specified BG/OBJ display layer bits in the Sub-engine DISPCNT register. */
#include <psz_msg_ui.h>

void SubDisplay_EnableBgLayers(u32 layer_mask)
{
    vu32 *disp_reg = REG_DB_DISPCNT_PTR;
    u32 active_layers = (*disp_reg & SUB_DISPCNT_LAYER_MASK) >> SUB_DISPCNT_LAYER_SHIFT;

    *disp_reg = (*disp_reg & ~SUB_DISPCNT_LAYER_MASK) | ((layer_mask | active_layers) << SUB_DISPCNT_LAYER_SHIFT);
}
