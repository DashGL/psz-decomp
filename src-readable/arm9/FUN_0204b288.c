// FUN_0204b288 - readable. matched: src/arm9/FUN_0204b288.c
/* Store a 3D fixed-point offset vector into an aura effect node. */
#include <psz_stage_v3.h>

void AuraFxBase_SetOffsetVec(AuraFxBaseV3 *node, fx32 off_x, fx32 off_y, fx32 off_z)
{
    node->offset_vec.x = off_x;
    node->offset_vec.y = off_y;
    node->offset_vec.z = off_z;
}
