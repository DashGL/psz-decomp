// FUN_0206e6a4 - readable. matched: src/arm9/FUN_0206e6a4.c
/* Recursively drain a ModelChainNode child list and destroy each child via vtable slot 1. */
#include <psz_field_ai.h>

void ModelInstance_DrainChain(ModelChainNode *node)
{
    if (node->child) {
        ModelInstance_DrainChain(node->child);
        if (node->child) {
            ModelChainVtable *vtbl = node->child->vtable;

            vtbl->destroy(node->child);
        }
    }
}
