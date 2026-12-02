// FUN_02076f90 - readable. matched: src/arm9/FUN_02076f90.c
/* Base-class teardown helper that restores FieldTrapBase vtable and unregisters its entity ID. */
#include <psz_gameplay_v4.h>

FieldGimmickBase *FieldTrapBase_Unregister(FieldGimmickBase *base)
{
    base->vtable = g_FieldTrapBaseVtbl;
    Gp4_UnregisterFieldEntity(g_FieldEntityMgr, base->entity_id);
    return base;
}
