// FUN_020481bc - readable. matched: src/arm9/FUN_020481bc.c
/* Construct a type-3 aura effect node with default alpha ceiling. */
#include <psz_stage_v3.h>

AuraFxType3V3 *AuraFxType3_Ctor(AuraFxType3V3 *node)
{
    FxNodeBase_CtorV3(node);
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_AuraFxType3VtableV3);
    node->elapsed = 0;
    node->max_alpha = AURA_FX_MAX_ALPHA;
    return node;
}
