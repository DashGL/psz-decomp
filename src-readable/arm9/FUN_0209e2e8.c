// FUN_0209e2e8 - readable. matched: src/arm9/FUN_0209e2e8.c
/* Look up the HUD palette identifier from the 3D palette table when the HUD is enabled. */
#include <psz_world_fx.h>

u32 FieldHud_GetPaletteId(FieldHudContext *hud_ctx)
{
    if (FieldHud_IsDisabled(hud_ctx))
        return 0;
    return g_FieldHudPaletteTable[hud_ctx->row_idx][hud_ctx->col_idx][hud_ctx->layer_idx];
}
