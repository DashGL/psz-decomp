// FUN_020765f8 - readable. matched: src/arm9/FUN_020765f8.c
/* Base-class teardown helper that restores FieldGimmickBase vtable and unregisters its entity ID. */
#include <psz_gameplay_v4.h>

FieldGimmickBase *FieldGimmickBase_Unregister(FieldGimmickBase *base)
{
    base->vtable = g_FieldGimmickBaseVtbl;
    Gp4_UnregisterFieldEntity(g_FieldEntityMgr, base->entity_id);
    return base;
}
