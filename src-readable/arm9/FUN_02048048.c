// FUN_02048048 - readable. matched: src/arm9/FUN_02048048.c
/* Construct a type-2 aura effect node with cleared mode parameter. */
#include <psz_stage_v3.h>

AuraFxType2V3 *AuraFxType2_Ctor(AuraFxType2V3 *node)
{
    FxNodeBase_CtorV3(node);
    STAGE_V3_ASSIGN_VTABLE(node->base.vtable, g_AuraFxType2VtableV3);
    node->mode_param = 0;
    return node;
}
