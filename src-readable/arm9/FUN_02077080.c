// FUN_02077080 - readable. matched: src/arm9/FUN_02077080.c
/* Destruct a FieldGateObj: delete its dynamic sub-model, embedded model, gimmick base, and node. */
#include <psz_gameplay_v4.h>

FieldGateObj *FieldGateObj_Dtor(FieldGateObj *gate)
{
    void *sub;

    gate->vtable = g_FieldGateVtbl;
    gate->gimmick_base.vtable = g_FieldGateSubVtbl;
    sub = gate->dyn_sub;
    GP4_DELETE_SUB_OBJ(sub, Gp4_SubModelNodeDtor, gate->dyn_sub = 0);
    Gp4_SubModelNodeDtor(gate->model_sub);
    FieldGimmickBase_Unregister(&gate->gimmick_base);
    Gp4_SceneNodeBaseDtor(gate);
    return gate;
}
