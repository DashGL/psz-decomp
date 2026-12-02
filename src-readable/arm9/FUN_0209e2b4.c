// FUN_0209e2b4 - readable. matched: src/arm9/FUN_0209e2b4.c
/* Look up the HUD icon identifier from the 3D icon table when the HUD is enabled. */
#include <psz_world_fx.h>

u32 FieldHud_GetIconId(FieldHudContext *hud_ctx)
{
    if (FieldHud_IsDisabled(hud_ctx))
        return 0;
    return g_FieldHudIconTable[hud_ctx->row_idx][hud_ctx->col_idx][hud_ctx->layer_idx];
}
