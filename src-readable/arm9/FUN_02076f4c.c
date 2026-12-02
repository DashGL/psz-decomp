// FUN_02076f4c - readable. matched: src/arm9/FUN_02076f4c.c
/* Destruct a FieldTrapBase sub-object by restoring its vtable and unregistering its entity ID. */
#include <psz_gameplay_v4.h>

FieldGimmickBase *FieldTrapBase_Dtor(FieldGimmickBase *base)
{
    base->vtable = g_FieldTrapBaseVtbl;
    Gp4_UnregisterFieldEntity(g_FieldEntityMgr, base->entity_id);
    return base;
}
