// FUN_02048fb4 - readable. matched: src/arm9/FUN_02048fb4.c
/* Construct a triple-child technique aura node with cleared child slots. */
#include <psz_stage_v3.h>

TechTripleNodeV3 *TechTripleNode_Ctor(TechTripleNodeV3 *node)
{
    TechAuraBase_Ctor(&node->aura);
    STAGE_V3_ASSIGN_VTABLE(node->aura.base.vtable, g_TechTripleNodeVtableV3);
    node->child_nodes[0] = 0;
    node->child_nodes[1] = 0;
    node->child_nodes[2] = 0;
    node->state_flag = 0;
    return node;
}
