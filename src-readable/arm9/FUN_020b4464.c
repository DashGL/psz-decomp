// FUN_020b4464 - readable. matched: src/arm9/FUN_020b4464.c
/* Release the drop-item FX slot without freeing the drop-item FX wrapper object. */
#include <psz_ui_v3.h>

DropItemFxObj *DropItemFx_Dtor(DropItemFxObj *fx)
{
    fx->vtable = g_DropItemFxVtable;
    ActorFx_ReleaseSlot(fx->effect);
    fx->effect = 0;
    return fx;
}
