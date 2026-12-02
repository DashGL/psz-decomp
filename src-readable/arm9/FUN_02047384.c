// FUN_02047384 - readable. matched: src/arm9/FUN_02047384.c
/* Randomize enabled Euler rotation axes on an aura effect node and refresh its matrix. */
#include <psz_stage_v3.h>

void AuraFx_RandomizeAngles(AuraFxBaseV3 *node)
{
    if (node->flags & AURA_FX_FLAG_RAND_ROT_X) {
        node->rot_x = FieldRand_ModV3(AURA_FX_ANGLE_RANGE);
        AuraFx_UpdateRotMtxV3(node);
    }
    if (node->flags & AURA_FX_FLAG_RAND_ROT_Y) {
        node->rot_y = FieldRand_ModV3(AURA_FX_ANGLE_RANGE);
        AuraFx_UpdateRotMtxV3(node);
    }
    if (node->flags & AURA_FX_FLAG_RAND_ROT_Z) {
        node->rot_z = FieldRand_ModV3(AURA_FX_ANGLE_RANGE);
        AuraFx_UpdateRotMtxV3(node);
    }
}
