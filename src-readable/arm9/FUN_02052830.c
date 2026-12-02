// FUN_02052830 - readable. matched: src/arm9/FUN_02052830.c
/* Reset a BattleFxObj's vtable, release its FX handle through the FX manager, and invalidate it. */
#include <psz_gameplay_v3.h>

BattleFxObj *BattleFxObj_Dtor(BattleFxObj *fx)
{
    fx->vtable = g_BattleFxVtbl;
    Gp3_FxMgrReleaseHandle(Gp3_FxMgrGetInstance(), fx->fx_handle);
    fx->fx_handle = BATTLE_FX_HANDLE_NONE;
    return fx;
}
