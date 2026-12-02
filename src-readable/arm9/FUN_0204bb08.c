// FUN_0204bb08 - readable. matched: src/arm9/FUN_0204bb08.c
/* Set both current and base RGB tint components on an aura effect node. */
#include <psz_stage_v3.h>

void AuraFxBase_SetTintColor(AuraFxBaseV3 *node, fx32 red, fx32 green, fx32 blue)
{
    node->cur_tint.x = red;
    node->base_tint.x = red;
    node->cur_tint.y = green;
    node->base_tint.y = green;
    node->cur_tint.z = blue;
    node->base_tint.z = node->cur_tint.z;
}
