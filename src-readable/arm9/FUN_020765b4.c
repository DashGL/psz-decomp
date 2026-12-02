// FUN_020765b4 - readable. matched: src/arm9/FUN_020765b4.c
/* Destruct a FieldGimmickBase sub-object by restoring its vtable and unregistering its entity ID. */
#include <psz_gameplay_v4.h>

FieldGimmickBase *FieldGimmickBase_Dtor(FieldGimmickBase *base)
{
    base->vtable = g_FieldGimmickBaseVtbl;
    Gp4_UnregisterFieldEntity(g_FieldEntityMgr, base->entity_id);
    return base;
}
