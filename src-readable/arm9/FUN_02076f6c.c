// FUN_02076f6c - readable. matched: src/arm9/FUN_02076f6c.c
/* Deleting destructor for a FieldTrapBase sub-object: unregister entity ID and free self. */
#include <psz_gameplay_v4.h>

FieldGimmickBase *FieldTrapBase_Delete(FieldGimmickBase *base)
{
    base->vtable = g_FieldTrapBaseVtbl;
    Gp4_UnregisterFieldEntity(g_FieldEntityMgr, base->entity_id);
    psz_delete(base);
    return base;
}
