// FUN_02080824 - readable. matched: src/arm9/FUN_02080824.c
/* Reset and delete the global ActorFxTable instance and clear its global pointer. */
#include <psz_gameplay_v3.h>

void ActorFxTable_DestroyGlobal(void)
{
    void *fx_table = g_ActorFxTable;
    GP3_SAFE_DELETE_NESTED(fx_table,
                           Gp3_ActorFxTableResetAll(fx_table); psz_delete(fx_table),
                           g_ActorFxTable = 0);
}
