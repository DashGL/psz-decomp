// FUN_020c3564 - readable. matched: src/arm9/FUN_020c3564.c
/* Construct a PaletteFadeCtrl instance by binding its vtable and resetting its state. */
#include <psz_engine_v3.h>

PaletteFadeCtrl *PaletteFade_Ctor(PaletteFadeCtrl *ctrl)
{
    ctrl->vtbl = g_PaletteFadeVtbl;
    PaletteFade_Reset(ctrl);
    return ctrl;
}
