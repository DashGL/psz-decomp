// FUN_02048854 - readable. matched: src/arm9/FUN_02048854.c
/* Assign an AuraFxNode's color word from the 6-entry g_AuraFxColorTable when in range. */
#include <psz_combat.h>

void AuraFx_SetColorSelector(AuraFxNode *node, s32 color_sel)
{
    if (color_sel < AURAFX_COLOR_SELECTOR_COUNT)
        node->color_val = g_AuraFxColorTable[color_sel];
}
