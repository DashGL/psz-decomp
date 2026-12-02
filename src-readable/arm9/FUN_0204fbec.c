// FUN_0204fbec - readable. matched: src/arm9/FUN_0204fbec.c
/* Toggle visibility on a Mag holder's primary and secondary render nodes. */
#include <psz_stage_v3.h>

void MagHolder_SetVisible(MagHolderV3 *holder, s32 visible)
{
    if (holder->primary_render)
        AuraFx_SetVisibleV3(holder->primary_render, visible);
    if (holder->secondary_render)
        AuraFx_SetVisibleV3(holder->secondary_render, visible);
}
