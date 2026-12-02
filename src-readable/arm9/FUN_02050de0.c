// FUN_02050de0 - readable. matched: src/arm9/FUN_02050de0.c
/* Invoke the registered cleanup callbacks for each non-null pointer in a combat sub-object. */
#include <psz_gameplay_v3.h>

void CombatSubObj_InvokeCleanup(CombatSubObj *sub_obj)
{
    if (sub_obj->primary)
        g_CombatCleanupA(sub_obj->primary);
    if (sub_obj->aux_a)
        g_CombatCleanupB(sub_obj->aux_a);
    if (sub_obj->aux_b)
        g_CombatCleanupB(sub_obj->aux_b);
}
