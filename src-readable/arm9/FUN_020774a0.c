// FUN_020774a0 - readable. matched: src/arm9/FUN_020774a0.c
/* Deleting destructor for a FieldChestObj: release effect handle, bases, and free self. */
#include <psz_gameplay_v4.h>

FieldChestObj *FieldChestObj_Delete(FieldChestObj *chest)
{
    void *fx;

    chest->vtable = g_FieldChestVtbl;
    chest->gimmick_base.vtable = g_FieldChestSubVtbl;
    fx = chest->fx_handle;
    if (fx) {
        Gp4_ReleasePropInstance(fx);
        chest->fx_handle = 0;
    }
    FieldGimmickBase_Unregister(&chest->gimmick_base);
    Gp4_SceneNodeBaseDtor(chest);
    psz_delete(chest);
    return chest;
}
