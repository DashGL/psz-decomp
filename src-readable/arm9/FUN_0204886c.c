// FUN_0204886c - readable. matched: src/arm9/FUN_0204886c.c
/* Allocate, construct, and initialize an aura beam effect node. */
#include <psz_stage_v3.h>

void *AuraFxBeamNode_Create(void *arg_a, void *arg_b, void *arg_c, void *arg_d)
{
    void *beam = psz_new(AURA_FX_BEAM_NODE_SIZE);
    if (beam)
        beam = AuraFxBeamNode_CtorV3(beam);
    if (beam)
        AuraFxBeamNode_InitV3(beam, arg_a, arg_b, arg_c, arg_d);
    return beam;
}
