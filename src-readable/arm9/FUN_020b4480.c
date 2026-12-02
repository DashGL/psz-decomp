// FUN_020b4480 - readable. matched: src/arm9/FUN_020b4480.c
/* Release the drop-item FX slot and free the drop-item FX wrapper object. */
#include <psz_ui_v3.h>

DropItemFxObj *DropItemFx_Delete(DropItemFxObj *fx)
{
    fx->vtable = g_DropItemFxVtable;
    ActorFx_ReleaseSlot(fx->effect);
    fx->effect = 0;
    psz_delete(fx);
    return fx;
}
