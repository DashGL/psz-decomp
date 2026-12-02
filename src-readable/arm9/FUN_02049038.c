// FUN_02049038 - readable. matched: src/arm9/FUN_02049038.c
/* Release all three child effect nodes in reverse order, destroy, and free the triple node. */
#include <psz_stage_v3.h>

TechTripleNodeV3 *TechTripleNode_Delete(TechTripleNodeV3 *node)
{
    STAGE_V3_ASSIGN_VTABLE(node->aura.base.vtable, g_TechTripleNodeVtableV3);
    if (node->child_nodes[2]) {
        AuraFx_ReleaseNodeV3(node->child_nodes[2]);
        node->child_nodes[2] = 0;
    }
    if (node->child_nodes[1]) {
        AuraFx_ReleaseNodeV3(node->child_nodes[1]);
        node->child_nodes[1] = 0;
    }
    if (node->child_nodes[0]) {
        AuraFx_ReleaseNodeV3(node->child_nodes[0]);
        node->child_nodes[0] = 0;
    }
    AuraFxBase_Dtor(&node->aura.base);
    psz_delete(node);
    return node;
}
