// FUN_0200c23c - readable. matched: src/arm9/FUN_0200c23c.c
/* Pop and invoke every registered destructor in the global C++ destructor chain. */
#include <psz_sdk_arm_v3.h>

void MW_DestroyGlobalChain(void)
{
    MwDestructorNode *node;

    while ((node = g_MwGlobalDtorChain)) {
        g_MwGlobalDtorChain = node->next;
        node->dtor(node->object, -1);
    }
}
