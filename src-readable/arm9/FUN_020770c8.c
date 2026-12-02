// FUN_020770c8 - readable. matched: src/arm9/FUN_020770c8.c
/* Deleting destructor for a FieldGateObj: release sub-models, bases, and free self. */
#include <psz_gameplay_v4.h>

FieldGateObj *FieldGateObj_Delete(FieldGateObj *gate)
{
    void *sub;

    gate->vtable = g_FieldGateVtbl;
    gate->gimmick_base.vtable = g_FieldGateSubVtbl;
    sub = gate->dyn_sub;
    GP4_DELETE_SUB_OBJ(sub, Gp4_SubModelNodeDtor, gate->dyn_sub = 0);
    Gp4_SubModelNodeDtor(gate->model_sub);
    FieldGimmickBase_Unregister(&gate->gimmick_base);
    Gp4_SceneNodeBaseDtor(gate);
    psz_delete(gate);
    return gate;
}
