// FUN_0200c594 - readable. matched: src/arm9/FUN_0200c594.c
/* Prepend a destructor node onto the global C++ destructor chain and return object. */
#include <psz_sdk_arm_v3.h>

void *MW_RegisterGlobalDestructor(void *object, void (*cleanup)(void *, s32), MwDestructorNode *node)
{
    node->next = g_MwGlobalDtorChain;
    node->dtor = cleanup;
    node->object = object;
    g_MwGlobalDtorChain = node;
    return object;
}
