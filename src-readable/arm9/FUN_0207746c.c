// FUN_0207746c - readable. matched: src/arm9/FUN_0207746c.c
/* Destruct a FieldChestObj: release its effect handle, gimmick base, and scene node base. */
#include <psz_gameplay_v4.h>

FieldChestObj *FieldChestObj_Dtor(FieldChestObj *chest)
{
    chest->vtable = g_FieldChestVtbl;
    chest->gimmick_base.vtable = g_FieldChestSubVtbl;
    if (chest->fx_handle) {
        Gp4_ReleasePropInstance(chest->fx_handle);
        chest->fx_handle = 0;
    }
    FieldGimmickBase_Unregister(&chest->gimmick_base);
    Gp4_SceneNodeBaseDtor(chest);
    return chest;
}
