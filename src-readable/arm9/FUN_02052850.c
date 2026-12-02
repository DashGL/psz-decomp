// FUN_02052850 - readable. matched: src/arm9/FUN_02052850.c
/* Destroy a BattleFxObj, release its FX handle through the FX manager, and free the object. */
#include <psz_gameplay_v3.h>

BattleFxObj *BattleFxObj_Delete(BattleFxObj *fx)
{
    fx->vtable = g_BattleFxVtbl;
    Gp3_FxMgrReleaseHandle(Gp3_FxMgrGetInstance(), fx->fx_handle);
    fx->fx_handle = BATTLE_FX_HANDLE_NONE;
    psz_delete(fx);
    return fx;
}
