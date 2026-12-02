// FUN_020765d4 - readable. matched: src/arm9/FUN_020765d4.c
/* Deleting destructor for a FieldGimmickBase sub-object: unregister entity ID and free self. */
#include <psz_gameplay_v4.h>

FieldGimmickBase *FieldGimmickBase_Delete(FieldGimmickBase *base)
{
    base->vtable = g_FieldGimmickBaseVtbl;
    Gp4_UnregisterFieldEntity(g_FieldEntityMgr, base->entity_id);
    psz_delete(base);
    return base;
}
