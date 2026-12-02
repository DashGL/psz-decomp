// FUN_02080b4c - readable. matched: src/arm9/FUN_02080b4c.c
/* Run the base AuraFx destructor on a status effect node and return self. */
#include <psz_gameplay_v2.h>

void *StatusFxNode_Dtor(void *fx_node)
{
    Gp2_AuraFxBaseDtor(fx_node);
    return fx_node;
}
