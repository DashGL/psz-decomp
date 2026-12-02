// FUN_020bc6d4 - readable. matched: src/arm9/FUN_020bc6d4.c
/* Lazily initialize the NavMesh factory singleton, allocate a node, and validate it. */
#include <psz_engine_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

NavMeshNodeCpp *NavMesh_CreateNode(NavMeshCreateArg *create_arg)
{
    if (!g_NavMeshFactoryPtr) {
        if (!(g_NavMeshFactoryInitFlags & 1)) {
            crt_register_atexit(&g_NavMeshFactoryStorage,
                                ENG5_FN_PTR(NavMeshFactory_Dtor),
                                &g_NavMeshFactoryAtexit);
            g_NavMeshFactoryInitFlags |= 1;
        }
        g_NavMeshFactoryPtr = &g_NavMeshFactoryStorage;
    }
    NavMeshNodeCpp *node = NavMeshFactory_AllocNode(g_NavMeshFactoryPtr, create_arg);
    if (!node)
        return 0;
    if (!node->Validate(create_arg->node_cfg)) {
        if (node)
            node->DestroySelf();
        return 0;
    }
    return node;
}

#ifdef __cplusplus
}
#endif
