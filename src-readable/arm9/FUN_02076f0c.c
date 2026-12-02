// FUN_02076f0c - readable. matched: src/arm9/FUN_02076f0c.c
/* Construct a FieldTrapBase sub-object, tag its trap type bit, and register it with the entity manager. */
#include <psz_gameplay_v4.h>

FieldGimmickBase *FieldTrapBase_Ctor(FieldGimmickBase *base, u32 entity_id, u32 owner_arg)
{
    base->vtable = g_FieldObjBaseVtbl;
    base->type_flags = 0;
    base->vtable = g_FieldTrapBaseVtbl;
    base->entity_id = entity_id;
    base->owner_arg = owner_arg;
    base->param_a = FIELD_GIMMICK_PARAM_NONE;
    base->param_b = FIELD_GIMMICK_PARAM_NONE;
    base->type_flags |= FIELD_TRAP_TYPE_BIT;
    Gp4_RegisterFieldEntity(g_FieldEntityMgr, base->entity_id, base);
    return base;
}
