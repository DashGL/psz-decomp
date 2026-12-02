// FUN_02080b58 - readable. matched: src/arm9/FUN_02080b58.c
/* Run the base AuraFx destructor, delete the status effect node, and return self. */
#include <psz_gameplay_v2.h>

void *StatusFxNode_Delete(void *fx_node)
{
    Gp2_AuraFxBaseDtor(fx_node);
    psz_delete(fx_node);
    return fx_node;
}
