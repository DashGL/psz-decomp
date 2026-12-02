// FUN_020c357c - readable. matched: src/arm9/FUN_020c357c.c
/* Delete a PaletteFadeCtrl instance via the core heap allocator. */
#include <psz_engine_v3.h>

PaletteFadeCtrl *PaletteFade_Delete(PaletteFadeCtrl *ctrl)
{
    psz_delete(ctrl);
    return ctrl;
}
